import { Instruction } from "./Instruction.ts";

export class InstructionLiteralChar extends Instruction {
  readonly #value: string;

  constructor(value: string) {
    super();
    this.#value = value;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([6]), new Uint8Array([this.#value.charCodeAt(0)])]);
  }
}
