import { Instruction } from "./Instruction.ts";

export class InstructionNot extends Instruction {
  readonly #subject: Instruction;

  constructor(subject: Instruction) {
    super();
    this.#subject = subject;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([13]), this.#subject.serialise()]);
  }
}
