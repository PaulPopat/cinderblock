import { Expression } from "./Expression.ts";
import { TokenTypeName, TokenWalker } from "#tokeniser";
import { _context, type EntryContext } from "./EntryContext.ts";
import type { LinkedExpression } from "#linked/LinkedExpression";
import type { LinkerContext } from "./LinkerContext.ts";
import { LinkedExpressionTuple } from "#linked/LinkedExpressionTuple";

export class ExpressionXmlAttribute extends Expression {
  static Parse(walker: TokenWalker, namespace: string, lookFor: Array<string>) {
    const [{ name, value }, done] = walker
      .text("name", TokenTypeName.PropertyName)
      .expect("=", TokenTypeName.Operator)
      .extract("value", (s) => Expression.ParseOne(s, namespace))
      .finish();

    return new ExpressionXmlAttribute(_context(walker, done, namespace), name.startsWith('"') ? JSON.parse(name) : name, value);
  }

  readonly #name: string;
  readonly #value: Expression;

  constructor(ctx: EntryContext, name: string, value: Expression) {
    super(ctx);
    this.#name = name;
    this.#value = value;
  }

  get name() {
    return this.#name;
  }

  get value() {
    return this.#value;
  }

  linked(left: LinkedExpression | undefined, ctx: LinkerContext): [LinkerContext, LinkedExpression] {
    return ctx.with("value", (c) => this.#value.linked(left, c)).finish(({ value }) => value);
  }
}
