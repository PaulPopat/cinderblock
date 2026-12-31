import type { Range } from "#utils";
import { InstructionReference, CreateFunc, type Instruction } from "#writer";
import { LinkedExpression } from "./LinkedExpression.ts";
import type { LinkedExpressionSide } from "./LinkedExpressionSide.ts";
import type { LinkedType } from "./LinkedType.ts";
import type { LinkedTypeArg } from "./LinkedTypeArg.ts";
import { LinkedTypePipeable } from "./LinkedTypePipeable.ts";

export class LinkedExpressionLet extends LinkedExpression {
  readonly #name: string;
  readonly #args: Array<LinkedTypeArg>;
  readonly #returns: LinkedType;
  readonly #sides: Array<LinkedExpressionSide>;
  readonly #children: Array<LinkedExpressionLet>;
  readonly #contents: (self: LinkedExpressionLet) => LinkedExpression;
  readonly #writeSelf: boolean;

  constructor(
    range: Range,
    name: string,
    args: Array<LinkedTypeArg>,
    returns: LinkedType,
    sides: Array<LinkedExpressionSide>,
    children: Array<LinkedExpressionLet>,
    contents: (self: LinkedExpressionLet) => LinkedExpression,
    writeSelf: boolean = true,
  ) {
    super(range);
    this.#name = name;
    this.#args = args;
    this.#returns = returns;
    this.#sides = sides;
    this.#children = children;
    this.#contents = contents;
    this.#writeSelf = writeSelf;
  }

  get name() {
    return this.#name;
  }

  get args() {
    return this.#args;
  }

  get resolution() {
    if (this.#args.length === 0) {
      return this.#returns;
    }

    return new LinkedTypePipeable(this.range, this.#args, this.#returns);
  }

  get instruction(): Instruction {
    return new InstructionReference(this.#name);
  }

  get #cnts() {
    return this.#contents(
      new LinkedExpressionLet(this.range, this.#name, this.#args, this.#returns, this.#sides, this.#children, this.#contents, false),
    );
  }

  get funcs(): Array<CreateFunc> {
    if (!this.#writeSelf) {
      return [];
    }

    return [this.func];
  }

  get func(): CreateFunc {
    return new CreateFunc({
      name: this.#name,
      vars: [...this.#children.flatMap((e) => e.funcs), ...this.#sides.flatMap((s) => s.funcs), ...this.#cnts.funcs].filter(
        (func, index, total) => total.findIndex((f) => f.name === func.name) === index,
      ),
      sides: this.#sides.map((s) => s.instruction),
      returns: this.#cnts.instruction,
      no_args: this.#args.length === 0,
      tags: {},
      args_shape: this.#args.map((a) => a.shape()),
      returns_shape: this.#cnts.resolution.shape(),
    });
  }
}
