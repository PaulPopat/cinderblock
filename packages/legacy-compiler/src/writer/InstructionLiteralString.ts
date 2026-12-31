import { Instruction } from "./Instruction.ts";

export class InstructionLiteralString extends Instruction {
  readonly #value: string;

  constructor(value: string) {
    super();
    this.#value = value;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([12]), this.makeString(this.#value)]);
  }
}
