import type { LinkedType } from "#linked/LinkedType";
import { LinkedTypeLiteralString } from "#linked/LinkedTypeLiteralString";
import { LinkedTypePrimitiveString } from "#linked/LinkedTypePrimitiveString";
import { TokenTypeName, type TokenWalker } from "#tokeniser";
import { _context, type EntryContext } from "./EntryContext.ts";
import type { LinkerContext } from "./LinkerContext.ts";
import { LinkerError } from "./LinkerError.ts";
import { Type } from "./Type.ts";
import { TypePrimitiveString } from "./TypePrimitiveString.ts";

export class TypeLiteralString extends TypePrimitiveString {
  static {
    Type.RegisterType({
      priority: 150,
      match: /^("([^"]|\\.)+"|"")$/gm,
      chainable: false,
      factory: (walker: TokenWalker, namespace, left?: Type) => {
        const [{ value }, done] = walker.text("value", TokenTypeName.String).finish();
        return new TypeLiteralString(_context(walker, done, namespace), new Function("return " + value)());
      },
    });
  }

  readonly #value: string;

  constructor(ctx: EntryContext, value: string) {
    super(ctx);
    this.#value = value;
  }

  linked(input: LinkedType | undefined, ctx: LinkerContext): [LinkerContext, LinkedType] {
    if (input && !(input instanceof LinkedTypePrimitiveString)) {
      throw new LinkerError("Invalid type", input.range);
    }

    return ctx.finish(() => new LinkedTypeLiteralString(this.range, this.#value));
  }
}
