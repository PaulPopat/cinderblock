import { InstructionOperator, type Instruction } from "#writer";
import { LinkedExpressionOperator } from "./LinkedExpressionOperator.ts";
import { LinkedTypePrimitive } from "./LinkedTypePrimitive.ts";
import { LinkedTypePrimitiveBool } from "./LinkedTypePrimitiveBool.ts";
import { WriterError } from "./WriterError.ts";

export class LinkedExpressionOperatorNotEquals extends LinkedExpressionOperator {
  get resolution() {
    return new LinkedTypePrimitiveBool(this.range);
  }

  get instruction(): Instruction {
    if (!(this.left.resolution instanceof LinkedTypePrimitive)) {
      throw new WriterError("Boolean required", this.range);
    }

    if (!(this.right.resolution instanceof LinkedTypePrimitive)) {
      throw new WriterError("Boolean required", this.range);
    }

    return new InstructionOperator("not_equals", this.left.instruction, this.right.instruction);
  }
}
