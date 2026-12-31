import { InstructionOperator, type Instruction } from "#writer";
import { LinkedExpressionOperator } from "./LinkedExpressionOperator.ts";
import { LinkedTypePrimitiveMaths } from "./LinkedTypePrimitiveMaths.ts";
import { WriterError } from "./WriterError.ts";

export class LinkedExpressionOperatorSubtract extends LinkedExpressionOperator {
  get resolution() {
    return this.left.resolution;
  }

  get instruction(): Instruction {
    if (!(this.left.resolution instanceof LinkedTypePrimitiveMaths)) {
      throw new WriterError("Primitive required", this.range);
    }

    if (!(this.right.resolution instanceof LinkedTypePrimitiveMaths)) {
      throw new WriterError("Primitive required", this.range);
    }

    return new InstructionOperator("subtract", this.left.instruction, this.right.instruction);
  }
}
