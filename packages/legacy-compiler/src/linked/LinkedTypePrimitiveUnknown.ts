import { ShapeUnknown, type Shape } from "#writer";
import type { LinkedType } from "./LinkedType.ts";
import { LinkedTypePrimitive } from "./LinkedTypePrimitive.ts";

export class LinkedTypePrimitiveUnknown extends LinkedTypePrimitive {
  get name() {
    return "unknown";
  }

  shape(): Shape {
    return new ShapeUnknown();
  }

  compatible(input: LinkedType): boolean {
    return true;
  }
}
