import { Shape } from "./Shape.ts";

export class ShapeString extends Shape {
  serialise(): Buffer {
    return Buffer.from(new Uint8Array([9]));
  }
}
