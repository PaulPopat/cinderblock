import { Shape } from "./Shape.ts";

export class ShapeLong extends Shape {
  serialise(): Buffer {
    return Buffer.from(new Uint8Array([6]));
  }
}
