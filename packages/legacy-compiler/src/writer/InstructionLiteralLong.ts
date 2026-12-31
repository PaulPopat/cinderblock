import { Instruction } from "./Instruction.ts";

export class InstructionLiteralLong extends Instruction {
  readonly #value: string;

  constructor(value: string) {
    super();
    this.#value = value;
  }

  serialise(): Buffer {
    const result = Buffer.from(new Uint8Array(8));
    const big = BigInt(this.#value);
    result.writeBigInt64LE(big, 0);
    return Buffer.concat([new Uint8Array([10]), result]);
  }
}
