import { Instruction } from "./Instruction.ts";

export class InstructionTernary extends Instruction {
  readonly #predicate: Instruction;
  readonly #positive: Instruction;
  readonly #negative: Instruction;

  constructor(predicate: Instruction, positive: Instruction, negative: Instruction) {
    super();
    this.#predicate = predicate;
    this.#positive = positive;
    this.#negative = negative;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([16]), this.#predicate.serialise(), this.#positive.serialise(), this.#negative.serialise()]);
  }
}
