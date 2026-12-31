import { Shape } from "./Shape.ts";

export class ShapeArg extends Shape {
  readonly #name: string;
  readonly #value: Shape;

  constructor(name: string, value: Shape) {
    super();
    this.#name = name;
    this.#value = value;
  }

  serialise(): Buffer {
    return Buffer.concat([this.makeString(this.#name), this.#value.serialise()]);
  }
}
