import { Shape } from "./Shape.ts";

export class ShapeBool extends Shape {
  serialise(): Buffer {
    return Buffer.from(new Uint8Array([1]));
  }
}
