import { Instruction } from "./Instruction.ts";

export class InstructionAccess extends Instruction {
  readonly #subject: Instruction;
  readonly #key: string;

  constructor(subject: Instruction, key: string) {
    super();
    this.#subject = subject;
    this.#key = key;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([0]), this.makeString(this.#key), this.#subject.serialise()]);
  }
}
