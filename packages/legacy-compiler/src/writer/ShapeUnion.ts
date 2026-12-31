import { Shape } from "./Shape.ts";

export class ShapeUnion extends Shape {
  readonly #args: Array<Shape>;

  constructor(args: Array<Shape>) {
    super();
    this.#args = args;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([12]), this.makeArray(this.#args, (value) => value.serialise())]);
  }
}
