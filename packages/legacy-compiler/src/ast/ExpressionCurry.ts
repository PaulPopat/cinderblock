import { Expression } from "./Expression.ts";
import { TokenTypeName } from "#tokeniser";
import { _context, type EntryContext } from "./EntryContext.ts";
import type { LinkedExpression } from "#linked/LinkedExpression";
import type { LinkerContext } from "./LinkerContext.ts";
import { ExpressionTuplePart } from "./ExpressionTuplePart.ts";
import { ExpressionTupleSpread } from "./ExpressionTupleSpread.ts";
import { LinkedExpressionTuple } from "#linked/LinkedExpressionTuple";
import { LinkerError } from "./LinkerError.ts";
import { LinkedTypePipeable } from "#linked/LinkedTypePipeable";
import { LinkedExpressionOperatorCurry } from "#linked/LinkedExpressionOperatorCurry";
import { ParserError } from "./ParserError.ts";

export class ExpressionCurry extends Expression {
  static {
    Expression.RegisterExpression({
      priority: 100,
      match: /^\($/gm,
      requireLeft: true,
      inOne: true,
      factory: (walker, namespace, lookFor, existing) => {
        if (!existing) {
          throw new ParserError("Expected left", walker);
        }

        const [{ value }, done] = walker
          .while(
            "value",
            (w) => (w.data === "(" || w.data === ",") && w.expect(["(", ","], TokenTypeName.Punctuation).data !== ")",
            (s) => {
              const next = s.expect(["(", ","], TokenTypeName.Punctuation);
              if (next.data === "...") {
                return ExpressionTupleSpread.Parse(next, namespace, [...lookFor, ",", ")"]);
              }

              return ExpressionTuplePart.Parse(next, namespace, [...lookFor, ",", ")"]);
            },
          )
          .if(
            (w) => w.data === "(",
            (w) => w.expect("(", TokenTypeName.Punctuation),
          )
          .if(
            (w) => w.data === ",",
            (w) => w.expect(",", TokenTypeName.Punctuation),
          )
          .expect(")", TokenTypeName.Punctuation)
          .finish();

        return new ExpressionCurry(_context(walker, done, namespace), existing, value);
      },
    });
  }

  readonly #left: Expression;
  readonly #parts: Array<ExpressionTuplePart | ExpressionTupleSpread>;

  constructor(ctx: EntryContext, left: Expression, parts: Array<ExpressionTuplePart | ExpressionTupleSpread>) {
    super(ctx);
    this.#left = left;
    this.#parts = parts;
  }

  get parts() {
    return this.#parts;
  }

  linked(left: LinkedExpression | undefined, ctx: LinkerContext): [LinkerContext, LinkedExpression] {
    return ctx
      .with("left", (c) => this.#left.linked(left, c))
      .mapWith(this.#parts, "parts", (c, i) => i.linked(left, c))
      .finish(({ parts, left }) => {
        const input = parts.flatMap((p) => {
          if (!(p instanceof LinkedExpressionTuple)) {
            throw new LinkerError("Tuple parts required", p.range);
          }

          return p.parts;
        });

        const left_resolution = left.resolution;
        if (!(left_resolution instanceof LinkedTypePipeable)) {
          throw new LinkerError("Pipeable expected", left.range);
        }

        for (const [key, value] of input) {
          if (!left_resolution.args.some((a) => a.name === key)) {
            throw new LinkerError("Arg not recognised", value.range);
          }
        }

        return new LinkedExpressionOperatorCurry(
          this.range,
          new LinkedExpressionTuple(
            this.range,
            parts.flatMap((p) => {
              if (!(p instanceof LinkedExpressionTuple)) {
                throw new LinkerError("Tuple parts required", p.range);
              }

              return p.parts;
            }),
          ),
          left,
        );
      });
  }
}
