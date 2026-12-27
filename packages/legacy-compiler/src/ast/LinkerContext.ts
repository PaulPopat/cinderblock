import type { Range } from "#utils";
import type { EntityNamespace } from "./EntityNamespace.ts";
import { LinkerError } from "./LinkerError.ts";

export class LinkerContext<TResult extends Record<string, unknown> = Record<never, unknown>> {
  static Empty(base: EntityNamespace, startName: string, allowUnsafe: boolean) {
    return new LinkerContext(base, startName, {}, {}, allowUnsafe);
  }

  readonly #base: EntityNamespace;
  readonly #namespace: string;
  readonly #searchable: Record<string, unknown>;
  readonly #result: TResult;
  readonly #allowUnsafe: boolean;

  private constructor(base: EntityNamespace, namespace: string, searchable: Record<string, unknown>, result: TResult, allowUnsafe: boolean) {
    this.#base = base;
    this.#namespace = namespace;
    this.#searchable = searchable;
    this.#result = result;
    this.#allowUnsafe = allowUnsafe;
  }

  get base() {
    return this.#base;
  }

  get closure() {
    return { ...this.#searchable };
  }

  search(name: string, from: Range) {
    if (this.#searchable[name]) {
      return this.#searchable[name];
    }

    const found = this.#base.search(name, this, false);
    if (found.length > 1) {
      throw new LinkerError("Ambiguous reference", from);
    }

    const item = found[0];
    if (!item) {
      return undefined;
    }

    return item;
  }

  searchable(name: string, result: (ctx: this) => [LinkerContext, unknown]) {
    const [ctx, entry] = result(this);
    return new LinkerContext(this.#base, "", { ...this.#searchable, ...ctx.#searchable, [name]: entry }, this.#result, this.#allowUnsafe);
  }

  with<TKey extends string, TEntry>(name: TKey, result: (ctx: this, existing: TResult) => [LinkerContext, TEntry]) {
    const [ctx, entry] = result(this, this.#result);
    return new LinkerContext(
      this.#base,
      this.#namespace,
      {
        ...this.#searchable,
        ...ctx.#searchable,
      },
      {
        ...this.#result,
        [name]: entry,
      } as TResult & { [key in TKey]: TEntry },
      this.#allowUnsafe,
    );
  }

  mapWith<TSubject, TKey extends string, TEntry extends unknown>(
    input: Array<TSubject>,
    name: TKey,
    result: (ctx: LinkerContext<TResult>, item: TSubject, existing: TResult) => [LinkerContext, TEntry],
  ) {
    let final: LinkerContext<TResult> = this;
    const res: Array<TEntry> = [];
    for (const item of input) {
      const [ctx, entry] = result(final, item, this.#result);
      final = new LinkerContext(this.#base, this.#namespace, { ...final.#searchable, ...ctx.#searchable }, final.#result, this.#allowUnsafe);
      res.push(entry);
    }

    return new LinkerContext(
      this.#base,
      this.#namespace,
      {
        ...this.#searchable,
        ...final.#searchable,
      },
      {
        ...this.#result,
        [name]: res,
      } as TResult & { [key in TKey]: Array<TEntry> },
      this.#allowUnsafe,
    );
  }

  break<TKey extends string, TEntry extends unknown>(name: TKey, result: (ctx: this) => [LinkerContext, TEntry]) {
    const [ctx, entry] = result(this);
    return new LinkerContext(
      this.#base,
      this.#namespace,
      this.#searchable,
      {
        ...this.#result,
        [name]: entry,
      } as TResult & { [key in TKey]: TEntry },
      this.#allowUnsafe,
    );
  }

  finish<T>(handler: (ctx: TResult) => T): [LinkerContext, T] {
    return [new LinkerContext(this.#base, this.#namespace, this.#searchable, {}, this.#allowUnsafe), handler(this.#result)];
  }

  finishSearchable<T>(name: string, handler: (ctx: TResult, self: this) => T): [LinkerContext, T] {
    const final = handler(this.#result, this);
    return [new LinkerContext(this.#base, this.#namespace, this.#searchable, {}, this.#allowUnsafe).searchable(name, (c) => [c, final]), final];
  }

  safetyState(state: "safe" | "unsafe", location: Range) {
    if (!this.#allowUnsafe && state === "unsafe") {
      throw new LinkerError("Cannot enter unsafe", location);
    }

    return new LinkerContext(this.#base, this.#namespace, this.#searchable, this.#result, state === "unsafe");
  }
}
