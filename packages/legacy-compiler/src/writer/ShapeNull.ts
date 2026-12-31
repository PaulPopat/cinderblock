import { Shape } from "./Shape.ts";

export class ShapeNull extends Shape {
  serialise(): Buffer {
    return Buffer.from(new Uint8Array([7]));
  }
}
