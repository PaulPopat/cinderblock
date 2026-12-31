import { Instruction } from "./Instruction.ts";
import type { Shape } from "./Shape.ts";

export class InstructionIs extends Instruction {
  readonly #left: Instruction;
  readonly #right: Shape;

  constructor(left: Instruction, right: Shape) {
    super();
    this.#left = left;
    this.#right = right;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([18]), this.#left.serialise(), this.#right.serialise()]);
  }
}
