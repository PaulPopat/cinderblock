type VariableSpec<TInput, TOutput> = {
  typename: number;
  isInput: (input: unknown) => input is TInput;
  variablise: (input: TInput) => unknown;
  extract: (output: TOutput) => unknown;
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
    variablise: (input: TInput) => unknown,
    extract: (output: TOutput) => unknown,
  ) {
    return new Parsers([...this.#parsers, { typename, isInput, variablise, extract }]);
  }

  parse(input: unknown) {
    const parser = this.#parsers.find((p) => p.isInput(input));
    if (!parser) {
      throw new Error("Invalid input type");
    }

    return { type: parser.typename, data: parser.variablise(input as any) };
  }

  extract(input: { type: number; data: unknown }) {
    return this.#parsers.find((p) => p.typename === input.type)?.extract(input.data as any);
  }
}
