import { Instruction } from "./Instruction.ts";

export class InstructionExternal extends Instruction {
  readonly #name: string;

  constructor(name: string) {
    super();
    this.#name = name;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([3]), this.makeString(this.#name)]);
  }
}
