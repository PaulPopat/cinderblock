import { InstructionOperator, type Instruction } from "#writer";
import { LinkedExpressionOperator } from "./LinkedExpressionOperator.ts";
import { LinkedTypePrimitiveBool } from "./LinkedTypePrimitiveBool.ts";
import { LinkedTypePrimitiveMaths } from "./LinkedTypePrimitiveMaths.ts";
import { WriterError } from "./WriterError.ts";

export class LinkedExpressionOperatorGreaterThan extends LinkedExpressionOperator {
  get resolution() {
    return new LinkedTypePrimitiveBool(this.range);
  }

  get instruction(): Instruction {
    if (!(this.left.resolution instanceof LinkedTypePrimitiveMaths)) {
      throw new WriterError("Boolean required", this.range);
    }

    if (!(this.right.resolution instanceof LinkedTypePrimitiveMaths)) {
      throw new WriterError("Boolean required", this.range);
    }

    return new InstructionOperator("greater_than", this.left.instruction, this.right.instruction);
  }
}
