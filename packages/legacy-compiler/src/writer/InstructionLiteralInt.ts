import { Instruction } from "./Instruction.ts";

export class InstructionLiteralInt extends Instruction {
  readonly #value: string;

  constructor(value: string) {
    super();
    this.#value = value;
  }

  serialise(): Buffer {
    const result = Buffer.from(new Uint8Array(4));
    result.writeInt32LE(Number.parseInt(this.#value), 0);
    return Buffer.concat([new Uint8Array([9]), result]);
  }
}
