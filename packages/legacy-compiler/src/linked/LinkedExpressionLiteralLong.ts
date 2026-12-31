import type { Range } from "#utils";
import { InstructionLiteralLong, type CreateFunc, type Instruction } from "#writer";
import { LinkedExpression } from "./LinkedExpression.ts";
import { LinkedTypePrimitiveLong } from "./LinkedTypePrimitiveLong.ts";

export class LinkedExpressionLiteralLong extends LinkedExpression {
  readonly #value: string;

  constructor(range: Range, value: string) {
    super(range);
    this.#value = value;
  }

  get value() {
    return this.#value;
  }

  get resolution() {
    return new LinkedTypePrimitiveLong(this.range);
  }

  get instruction(): Instruction {
    return new InstructionLiteralLong(this.#value);
  }

  get funcs(): Array<CreateFunc> {
    return [];
  }
}
