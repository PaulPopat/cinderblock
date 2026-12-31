import { Shape } from "./Shape.ts";
import type { ShapeArg } from "./ShapeArg.ts";

export class ShapePipeable extends Shape {
  readonly #args: Array<ShapeArg>;
  readonly #returns: Shape;

  constructor(args: Array<ShapeArg>, returns: Shape) {
    super();
    this.#args = args;
    this.#returns = returns;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([8]), this.makeArray(this.#args, (a) => a.serialise()), this.#returns.serialise()]);
  }
}
