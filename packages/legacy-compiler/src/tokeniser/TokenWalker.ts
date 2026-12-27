import { Location, Range } from "#utils";
import type { Entry } from "../ast/Entry.ts";
import { ParserError } from "../ast/ParserError.ts";
import { Namer } from "./Namer.ts";
import type { Token } from "./Token.ts";
import { TokenType } from "./TokenType.ts";
import type { TokenTypeName } from "./TokenTypeName.ts";

export class TokenWalker<TContext extends Record<never, never> = Record<never, never>> {
  static start(tokens: Array<Token>) {
    return new TokenWalker({}, tokens, [], 0, Namer.Start);
  }

  static get empty() {
    return this.start([]);
  }

  readonly #data: TContext;
  readonly #tokens: Array<Token>;
  readonly #types: Array<TokenType>;
  readonly #index: number;
  readonly #namer: Namer;

  private constructor(data: TContext, tokens: Array<Token>, types: Array<TokenType>, index: number, namer: Namer) {
    this.#data = data;
    this.#tokens = tokens;
    this.#types = types;
    this.#index = index;
    this.#namer = namer;
  }

  get current() {
    const current = this.#tokens[this.#index];
    if (!current) throw new Error("At the end of the file");
    return current;
  }

  get data() {
    return this.current.data;
  }

  get done() {
    return this.#tokens.length <= this.#index;
  }

  get types() {
    return [...this.#types];
  }

  get previous() {
    return new TokenWalker(this.#data, this.#tokens, this.#types, this.#index - 1, this.#namer);
  }

  get #next() {
    return new TokenWalker(this.#data, this.#tokens, this.#types, this.#index + 1, this.#namer);
  }

  get range() {
    const current = this.#tokens[this.#index];
    if (!current) return new Range(Location.empty, Location.empty);
    return current.range;
  }

  get location() {
    return this.range.from;
  }

  nextIs(expect: Array<string> | string) {
    if (this.#next.done) return false;
    if (typeof expect === "string") expect = [expect];
    return expect.includes(this.#next.data);
  }

  expect(expected: Array<string> | string, typeName: TokenTypeName) {
    if (typeof expected === "string") expected = [expected];
    if (!expected.includes(this.data)) {
      throw new ParserError(`Expected ${expected.join(", ")} but found ${this.data}`, this);
    }

    return new TokenWalker(this.#data, this.#tokens, [...this.#types, new TokenType(this.range, undefined, typeName)], this.#index + 1, this.#namer);
  }

  flag<TKey extends string>(expected: Array<string> | string, name: TKey, typeName: TokenTypeName) {
    if (typeof expected === "string") expected = [expected];

    if (!expected.includes(this.data)) {
      return new TokenWalker(
        {
          ...this.#data,
          [name]: false,
        } as TContext & { [key in TKey]: boolean },
        this.#tokens,
        this.#types,
        this.#index,
        this.#namer,
      );
    }

    return new TokenWalker(
      {
        ...this.#data,
        [name]: true,
      } as TContext & { [key in TKey]: boolean },
      this.#tokens,
      [...this.#types, new TokenType(this.range, undefined, typeName)],
      this.#index + 1,
      this.#namer,
    );
  }

  extract<TKey extends string, TResult extends Entry>(name: TKey, extractor: (walker: TokenWalker, soFar: TContext) => TResult) {
    type NewContext = TContext & {
      [key in TKey]: TResult;
    };
    const result = extractor(new TokenWalker({}, this.#tokens, this.#types, this.#index, this.#namer), this.#data);

    return new TokenWalker<NewContext>(
      { ...this.#data, [name]: result } as NewContext,
      result.done.#tokens,
      result.done.#types,
      result.done.#index,
      result.done.#namer,
    );
  }

  if<TResult extends Record<never, never>>(
    predicate: (store: TokenWalker) => boolean,
    extractor: (walker: TokenWalker<TContext>, current: TContext) => TokenWalker<TContext & TResult>,
  ): TokenWalker<TContext & Partial<TResult>> {
    if (!predicate(this)) return this;
    return extractor(this, this.#data);
  }

  text<TKey extends string>(name: TKey, typeName: TokenTypeName) {
    type NewContext = TContext & {
      [key in TKey]: string;
    };
    return new TokenWalker<NewContext>(
      {
        ...this.#data,
        [name]: this.data,
      } as NewContext,
      this.#tokens,
      [...this.#types, new TokenType(this.range, undefined, typeName)],
      this.#index + 1,
      this.#namer,
    );
  }

  internal<TKey extends string>(name: TKey, existing?: string) {
    type NewContext = TContext & {
      [key in TKey]: string;
    };
    return new TokenWalker<NewContext>(
      {
        ...this.#data,
        [name]: existing ?? this.#namer.name,
      } as NewContext,
      this.#tokens,
      this.#types,
      this.#index,
      existing != null ? this.#namer : this.#namer.next,
    );
  }

  while<TKey extends string, TResult extends Entry, TWhile>(
    name: TKey,
    predicate: (store: TokenWalker) => TWhile,
    extractor: (store: TokenWalker, whileResult: TWhile, existing: TContext) => TResult,
  ) {
    type NewContext = TContext & { [key in TKey]: Array<TResult> };
    let result: Array<TResult> = [];
    let whileResult: TWhile;
    let newStore: TokenWalker = this;

    while (!newStore.done && (whileResult = predicate(newStore))) {
      const baseExtract = extractor(
        new TokenWalker({}, newStore.#tokens, newStore.#types, newStore.#index, newStore.#namer),
        whileResult,
        this.#data,
      );
      result = [...result, baseExtract];
      newStore = baseExtract.done;
    }

    return new TokenWalker<NewContext>(
      { ...this.#data, [name]: result } as NewContext,
      newStore.#tokens,
      newStore.#types,
      newStore.#index,
      newStore.#namer,
    );
  }

  reduce<TKey extends string, TResult extends Entry, TWhile>(
    name: TKey,
    predicate: (store: TokenWalker, previous?: TResult) => TWhile,
    extractor: (store: TokenWalker, whileResult: TWhile, previous?: TResult) => TResult,
    previous?: TResult,
  ) {
    type NewContext = TContext & { [key in TKey]: TResult };
    let result: TResult | undefined = previous;
    let whileResult: TWhile;
    let newStore: TokenWalker = this;

    while (!newStore.done && (whileResult = predicate(newStore, result))) {
      result = extractor(new TokenWalker({}, newStore.#tokens, newStore.#types, newStore.#index, newStore.#namer), whileResult, result);
      newStore = result.done;
    }

    return new TokenWalker<NewContext>(
      { ...this.#data, [name]: result } as NewContext,
      newStore.#tokens,
      newStore.#types,
      newStore.#index,
      newStore.#namer,
    );
  }

  finish() {
    return [this.#data, this] as const;
  }

  with(tokens: Array<Token>) {
    return new TokenWalker(this.#data, [...this.#tokens, ...tokens], this.#types, this.#index, this.#namer);
  }
}
