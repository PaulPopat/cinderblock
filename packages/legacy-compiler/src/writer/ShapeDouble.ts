import { Shape } from "./Shape.ts";

export class ShapeDouble extends Shape {
  serialise(): Buffer {
    return Buffer.from(new Uint8Array([3]));
  }
}
