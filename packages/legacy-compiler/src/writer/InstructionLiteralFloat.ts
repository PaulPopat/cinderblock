import { Instruction } from "./Instruction.ts";

export class InstructionLiteralFloat extends Instruction {
  readonly #value: string;

  constructor(value: string) {
    super();
    this.#value = value;
  }

  serialise(): Buffer {
    const result = Buffer.from(new Uint8Array(4));
    result.writeFloatLE(Number.parseFloat(this.#value), 0);
    return Buffer.concat([new Uint8Array([8]), result]);
  }
}
