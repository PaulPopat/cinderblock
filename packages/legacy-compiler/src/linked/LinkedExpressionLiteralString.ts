import type { Range } from "#utils";
import { InstructionLiteralString, type CreateFunc, type Instruction } from "#writer";
import { LinkedExpression } from "./LinkedExpression.ts";
import { LinkedTypePrimitiveString } from "./LinkedTypePrimitiveString.ts";

export class LinkedExpressionLiteralString extends LinkedExpression {
  readonly #value: string;

  constructor(range: Range, value: string) {
    super(range);
    this.#value = value;
  }

  get value() {
    return this.#value;
  }

  get resolution() {
    return new LinkedTypePrimitiveString(this.range);
  }

  get instruction(): Instruction {
    return new InstructionLiteralString(this.#value);
  }

  get funcs(): Array<CreateFunc> {
    return [];
  }
}
