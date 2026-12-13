import { Expression } from "./Expression.ts";
import { TokenTypeName } from "#tokeniser";
import { _context, type EntryContext } from "./EntryContext.ts";
import type { LinkedExpression } from "#linked/LinkedExpression";
import type { LinkerContext } from "./LinkerContext.ts";
import { LinkedExpressionTuple } from "#linked/LinkedExpressionTuple";
import { ExpressionXmlAttribute } from "./ExpressionXmlAttribute.ts";
import { LinkedExpressionLiteralArray } from "#linked/LinkedExpressionLiteralArray";
import { LinkedTypePrimitiveUnknown } from "#linked/LinkedTypePrimitiveUnknown";
import { LinkedTypeTuple } from "#linked/LinkedTypeTuple";
import { LinkedTypeArg } from "#linked/LinkedTypeArg";
import { LinkedTypePrimitiveString } from "#linked/LinkedTypePrimitiveString";
import { LinkedExpressionLiteralString } from "#linked/LinkedExpressionLiteralString";

export class ExpressionXmlEntity extends Expression {
  static {
    Expression.RegisterExpression({
      priority: 10,
      match: /^<$/gm,
      factory: (walker, namespace, lookFor, existing) => {
        const [{ tag, att, children }, done] = walker
          .expect("<", TokenTypeName.Operator)
          .extract("tag", (w) => Expression.ParseOne(w, namespace))
          .while(
            "att",
            (w) => w.data !== ">" && w.data !== "/>",
            (w) => ExpressionXmlAttribute.Parse(w, namespace, lookFor),
          )
          .if(
            (w) => w.data === ">",
            (w) =>
              w.expect(">", TokenTypeName.Operator).while(
                "children",
                (w) => w.data !== "</>",
                (w) => Expression.ParseOne(w, namespace),
              ),
          )
          .if(
            (w) => w.data === "/>",
            (w) => w.expect("/>", TokenTypeName.Operator),
          )
          .if(
            (w) => w.data === "</>",
            (w) => w.expect("</>", TokenTypeName.Operator),
          )
          .finish();

        return new ExpressionXmlEntity(_context(walker, done, namespace), tag, att, children ?? []);
      },
    });
  }

  readonly #tag: Expression;
  readonly #attributes: Array<ExpressionXmlAttribute>;
  readonly #children: Array<Expression>;

  constructor(ctx: EntryContext, tag: Expression, attributes: Array<ExpressionXmlAttribute>, children: Array<Expression>) {
    super(ctx);
    this.#tag = tag;
    this.#attributes = attributes;
    this.#children = children;
  }

  linked(left: LinkedExpression | undefined, ctx: LinkerContext): [LinkerContext, LinkedExpression] {
    return ctx
      .with("tag", (c) => this.#tag.linked(left, c))
      .mapWith(this.#attributes, "attributes", (c, i) => i.linked(left, c))
      .mapWith(this.#children, "children", (c, i) => i.linked(left, c))
      .finish(
        ({ tag, attributes, children }) =>
          new LinkedExpressionTuple(this.range, [
            ["_s", tag],
            [
              "att",
              new LinkedExpressionLiteralArray(
                this.range,
                attributes.map(
                  (a, i) =>
                    new LinkedExpressionTuple(this.range, [
                      ["key", new LinkedExpressionLiteralString(this.range, this.#attributes[i]!.name)],
                      ["value", a],
                    ]),
                ),
                new LinkedTypeTuple(this.range, [
                  new LinkedTypeArg(this.range, new LinkedTypePrimitiveString(this.range), "key"),
                  new LinkedTypeArg(this.range, attributes[0]?.resolution ?? new LinkedTypePrimitiveUnknown(this.range), "value"),
                ]),
              ),
            ],
            ["sub", new LinkedExpressionLiteralArray(this.range, children, new LinkedTypePrimitiveUnknown(this.range))],
          ]),
      );
  }
}
