import type { Range } from "#utils";
import { ShapeLiteralString, type Shape } from "#writer";
import { LinkedType } from "./LinkedType.ts";
import { LinkedTypePrimitiveString } from "./LinkedTypePrimitiveString.ts";

export class LinkedTypeLiteralString extends LinkedTypePrimitiveString {
  readonly #value: string;

  constructor(range: Range, value: string) {
    super(range);
    this.#value = value;
  }

  get value() {
    return this.#value;
  }

  shape(): Shape {
    return new ShapeLiteralString(this.#value);
  }

  compatible(input: LinkedType): boolean {
    return input instanceof LinkedTypeLiteralString && this.#value === input.value;
  }
}
