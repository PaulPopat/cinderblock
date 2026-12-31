import { Instruction } from "./Instruction.ts";

export class InstructionLiteralDouble extends Instruction {
  readonly #value: string;

  constructor(value: string) {
    super();
    this.#value = value;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([7]), this.makeString(this.#value)]);
  }
}
