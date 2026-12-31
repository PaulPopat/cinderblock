import { Shape } from "./Shape.ts";

export class ShapeTuple extends Shape {
  readonly #args: Array<[string, Shape]>;

  constructor(args: Array<[string, Shape]>) {
    super();
    this.#args = args;
  }

  serialise(): Buffer {
    return Buffer.concat([
      new Uint8Array([10]),
      this.makeArray(this.#args, ([key, value]) => Buffer.concat([this.makeString(key), value.serialise()])),
    ]);
  }
}
