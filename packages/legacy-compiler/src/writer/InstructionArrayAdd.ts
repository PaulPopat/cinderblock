import { Instruction } from "./Instruction.ts";

export class InstructionArrayAdd extends Instruction {
  readonly #left: Instruction;
  readonly #right: Instruction;

  constructor(left: Instruction, right: Instruction) {
    super();
    this.#left = left;
    this.#right = right;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([2]), this.#left.serialise(), this.#right.serialise()]);
  }
}
