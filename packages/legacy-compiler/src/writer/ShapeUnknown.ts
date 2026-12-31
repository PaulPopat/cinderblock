import { Shape } from "./Shape.ts";

export class ShapeUnknown extends Shape {
  serialise(): Buffer {
    return Buffer.from(new Uint8Array([11]));
  }
}
