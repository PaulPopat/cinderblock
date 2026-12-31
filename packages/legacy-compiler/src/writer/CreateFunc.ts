import type { Instruction } from "./Instruction.ts";
import { Serialiser } from "./Serialiser.ts";
import type { Shape } from "./Shape.ts";
import type { ShapeArg } from "./ShapeArg.ts";

export type CreateFuncProps = {
  name: string;
  sides: Array<Instruction>;
  vars: Array<CreateFunc>;
  returns: Instruction;
  no_args: boolean;
  tags: Record<string, string>;
  args_shape: Array<ShapeArg>;
  returns_shape: Shape;
};

export class CreateFunc extends Serialiser {
  readonly #props: CreateFuncProps;

  constructor(props: CreateFuncProps) {
    super();
    this.#props = props;
  }

  get name() {
    return this.#props.name;
  }

  serialise(): Buffer {
    return Buffer.concat([
      this.makeString(this.#props.name),
      new Uint8Array([this.#props.no_args ? 1 : 0]),
      this.serialiseArray(this.#props.vars),
      this.serialiseArray(this.#props.sides),
      this.#props.returns.serialise(),
      this.serialiseArray(this.#props.args_shape),
      this.#props.returns_shape.serialise(),
    ]);
  }
}
