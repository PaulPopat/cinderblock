import { Shape } from "./Shape.ts";

export class ShapeInt extends Shape {
  serialise(): Buffer {
    return Buffer.from(new Uint8Array([5]));
  }
}
