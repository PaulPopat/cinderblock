import type { Range } from "#utils";
import {
  InstructionIs,
  InstructionLiteralNull,
  InstructionOperator,
  InstructionTernary,
  InstructionTuple,
  type CreateFunc,
  type Instruction,
} from "#writer";
import { LinkedExpression } from "./LinkedExpression.ts";
import type { LinkedExpressionLet } from "./LinkedExpressionLet.ts";
import { LinkedTypePipeable } from "./LinkedTypePipeable.ts";
import { LinkedTypePrimitiveUnknown } from "./LinkedTypePrimitiveUnknown.ts";
import { WriterError } from "./WriterError.ts";

export class LinkedExpressionMatch extends LinkedExpression {
  readonly #subject: LinkedExpression;
  readonly #matchers: Array<LinkedExpressionLet>;

  constructor(range: Range, subject: LinkedExpression, matchers: Array<LinkedExpressionLet>) {
    super(range);
    this.#subject = subject;
    this.#matchers = matchers;
  }

  get resolution() {
    const result = this.#matchers[0]?.resolution;
    if (result instanceof LinkedTypePipeable) {
      return result.returns;
    }

    if (result) return result;

    return new LinkedTypePrimitiveUnknown(this.range);
  }

  get instruction(): Instruction {
    return this.#matchers.reduce((instruction, matcher): Instruction => {
      const type = matcher.args.find((a) => a.name === "_s")?.type;
      if (!type) {
        throw new WriterError("Subject required", matcher.range);
      }

      return new InstructionTernary(
        new InstructionIs(this.#subject.instruction, type.shape()),
        new InstructionOperator("pipe", new InstructionTuple([["_s", this.#subject.instruction]]), matcher.instruction),
        instruction,
      );
    }, new InstructionLiteralNull());
  }

  get funcs(): Array<CreateFunc> {
    return [...this.#subject.funcs, ...this.#matchers.flatMap((p) => p.funcs)];
  }
}
