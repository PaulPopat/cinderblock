import { Shape } from "./Shape.ts";

export class ShapeLiteralString extends Shape {
  readonly #name: string;

  constructor(name: string) {
    super();
    this.#name = name;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([13]), this.makeString(this.#name)]);
  }
}
