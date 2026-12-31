import { Instruction } from "./Instruction.ts";

export class InstructionLiteralBool extends Instruction {
  readonly #value: boolean;

  constructor(value: boolean) {
    super();
    this.#value = value;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([5]), new Uint8Array([this.#value ? 1 : 0])]);
  }
}
