import { Shape } from "./Shape.ts";

export class ShapeFloat extends Shape {
  serialise(): Buffer {
    return Buffer.from(new Uint8Array([4]));
  }
}
