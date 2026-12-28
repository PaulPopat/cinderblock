import type { Range } from "#utils";
import type { CreateFunc, Instruction } from "#writer";
import { LinkedExpression } from "./LinkedExpression.ts";
import { LinkedTypePrimitiveNull } from "./LinkedTypePrimitiveNull.ts";

export class LinkedExpressionSide extends LinkedExpression {
  readonly #contents: LinkedExpression;

  constructor(range: Range, contents: LinkedExpression) {
    super(range);
    this.#contents = contents;
  }

  get resolution() {
    return new LinkedTypePrimitiveNull(this.range);
  }

  get instruction(): Instruction {
    return this.#contents.instruction;
  }

  get funcs(): Array<CreateFunc> {
    return this.#contents.funcs;
  }
}
