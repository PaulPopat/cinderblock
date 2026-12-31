import { Shape } from "./Shape.ts";

export class ShapeArray extends Shape {
  readonly #value: Shape;

  constructor(value: Shape) {
    super();
    this.#value = value;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([0]), this.#value.serialise()]);
  }
}
