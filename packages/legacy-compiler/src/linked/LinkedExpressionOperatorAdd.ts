import { InstructionOperator, type Instruction } from "#writer";
import { LinkedExpressionOperator } from "./LinkedExpressionOperator.ts";
import { LinkedTypePrimitiveMaths } from "./LinkedTypePrimitiveMaths.ts";
import { LinkedTypePrimitiveString } from "./LinkedTypePrimitiveString.ts";
import { WriterError } from "./WriterError.ts";

export class LinkedExpressionOperatorAdd extends LinkedExpressionOperator {
  get resolution() {
    return this.left.resolution;
  }

  get instruction(): Instruction {
    if (
      (this.left.resolution instanceof LinkedTypePrimitiveMaths && this.right.resolution instanceof LinkedTypePrimitiveMaths) ||
      (this.left.resolution instanceof LinkedTypePrimitiveString && this.right.resolution instanceof LinkedTypePrimitiveString)
    ) {
      return new InstructionOperator("add", this.left.instruction, this.right.instruction);
    }

    throw new WriterError("Invalid Maths", this.range);
  }
}
