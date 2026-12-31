import { Instruction } from "./Instruction.ts";

export class InstructionArg extends Instruction {
  readonly #name: string;

  constructor(name: string) {
    super();
    this.#name = name;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([1]), this.makeString(this.#name)]);
  }
}
