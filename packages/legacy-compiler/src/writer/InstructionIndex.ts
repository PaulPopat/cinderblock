import { Instruction } from "./Instruction.ts";

export class InstructionIndex extends Instruction {
  readonly #index: Instruction;
  readonly #subject: Instruction;

  constructor(index: Instruction, subject: Instruction) {
    super();
    this.#index = index;
    this.#subject = subject;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([19]), this.#index.serialise(), this.#subject.serialise()]);
  }
}
