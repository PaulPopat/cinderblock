import { Shape } from "./Shape.ts";

export class ShapeChar extends Shape {
  serialise(): Buffer {
    return Buffer.from(new Uint8Array([2]));
  }
}
