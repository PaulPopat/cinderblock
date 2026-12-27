import { compileCinderblock, type BinaryData } from "@cinderblock-lang/legacy-compiler";

export class Inline {
  readonly #data: BinaryData;

  constructor(code: string) {
    this.#data = compileCinderblock([["inline", code]]);
  }

  get types() {
    return this.#data.types;
  }
}
