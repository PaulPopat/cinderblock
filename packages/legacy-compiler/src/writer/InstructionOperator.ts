import { Instruction } from "./Instruction.ts";

const operators = Object.freeze({
  add: 0,
  and: 1,
  divide: 2,
  equals: 3,
  greater_than: 4,
  greater_than_or_equal_to: 5,
  in: 6,
  less_than: 7,
  less_than_or_equal_to: 8,
  multiply: 9,
  not_equals: 10,
  or: 11,
  partial_pipe: 12,
  pipe: 13,
  subtract: 14,
  modulo: 15,
});

export type InstructionOperatorType = keyof typeof operators;

export class InstructionOperator extends Instruction {
  readonly #type: InstructionOperatorType;
  readonly #left: Instruction;
  readonly #right: Instruction;

  constructor(type: InstructionOperatorType, left: Instruction, right: Instruction) {
    super();
    this.#type = type;
    this.#left = left;
    this.#right = right;
  }

  serialise(): Buffer {
    return Buffer.concat([new Uint8Array([14, operators[this.#type]]), this.#left.serialise(), this.#right.serialise()]);
  }
}
