import { ShapeString, type Shape } from "#writer";
import type { LinkedType } from "./LinkedType.ts";
import { LinkedTypePrimitive } from "./LinkedTypePrimitive.ts";

export class LinkedTypePrimitiveString extends LinkedTypePrimitive {
  get name() {
    return "string";
  }

  shape(): Shape {
    return new ShapeString();
  }

  compatible(input: LinkedType): boolean {
    return input instanceof LinkedTypePrimitiveString;
  }
}
