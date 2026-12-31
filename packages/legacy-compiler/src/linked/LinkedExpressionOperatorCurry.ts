import { InstructionOperator, type Instruction } from "#writer";
import { LinkedExpressionOperator } from "./LinkedExpressionOperator.ts";
import { LinkedTypePipeable } from "./LinkedTypePipeable.ts";
import { LinkedTypeTuple } from "./LinkedTypeTuple.ts";
import { WriterError } from "./WriterError.ts";

export class LinkedExpressionOperatorCurry extends LinkedExpressionOperator {
  get resolution() {
    const input = this.left.resolution;
    if (!(input instanceof LinkedTypeTuple)) {
      throw new WriterError("Tuple required", this.range);
    }

    const right = this.right.resolution;
    if (right instanceof LinkedTypePipeable) {
      return new LinkedTypePipeable(
        this.range,
        right.args.filter((r) => !input.args.find((a) => a.name === r.name)),
        right.returns,
      );
    }

    throw new WriterError("Invalid curry", this.range);
  }

  get instruction(): Instruction {
    const input = this.left.resolution;
    if (!(input instanceof LinkedTypeTuple)) {
      throw new WriterError("Tuple required", this.range);
    }

    const right = this.right.resolution;
    if (right instanceof LinkedTypePipeable) {
      for (const arg of input.args) {
        const match = right.args.find((a) => a.name === arg.name);
        if (!match) continue;

        if (!match.compatible(arg)) {
          throw new WriterError(`Arg ${arg.name} is not compatible`, this.range);
        }
      }

      return new InstructionOperator("partial_pipe", this.left.instruction, this.right.instruction);
    }

    throw new WriterError("Invalid curry", this.range);
  }
}
