import { Instruction } from "./Instruction.ts";

export class InstructionLiteralArray extends Instruction {
  readonly #subject: Array<Instruction>;

  constructor(subject: Array<Instruction>) {
    super();
    this.#subject = subject;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([4]), this.makeArray(this.#subject, (d) => d.serialise())]);
  }
}
