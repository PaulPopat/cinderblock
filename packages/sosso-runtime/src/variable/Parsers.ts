import type { CinderBlockBinary } from "../CinderBlockBinary.ts";

type VariableSpec<TInput, TOutput> = {
  typename: number;
  isInput: (input: unknown) => input is TInput;
  variablise: (input: TInput, app: CinderBlockBinary) => unknown;
  extract: (output: TOutput, app: CinderBlockBinary) => unknown;
};

export class Parsers {
  static get Empty() {
    return new Parsers([]);
  }

  readonly #parsers: Array<VariableSpec<any, any>>;

  private constructor(parsers: Array<VariableSpec<any, any>>) {
    this.#parsers = parsers;
  }

  with<TInput, TOutput>(
    typename: number,
    isInput: (input: unknown) => input is TInput,
    variablise: (input: TInput, app: CinderBlockBinary) => unknown,
    extract: (output: TOutput, app: CinderBlockBinary) => unknown,
  ) {
    return new Parsers([...this.#parsers, { typename, isInput, variablise, extract }]);
  }

  parse(input: unknown, app: CinderBlockBinary) {
    const parser = this.#parsers.find((p) => p.isInput(input));
    if (!parser) {
      throw new Error("Invalid input type");
    }

    return { type: parser.typename, data: parser.variablise(input as any, app) };
  }

  extract(input: { type: number; data: unknown }, app: CinderBlockBinary) {
    return this.#parsers.find((p) => p.typename === input.type)?.extract(input.data as any, app);
  }
}
