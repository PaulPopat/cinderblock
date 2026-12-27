import { Expression } from "./Expression.ts";
import { Entity } from "./Entity.ts";
import { TokenTypeName } from "#tokeniser";
import { _context, type EntryContext } from "./EntryContext.ts";
import type { LinkedEntry } from "#linked/LinkedEntry";
import type { LinkerContext } from "./LinkerContext.ts";
import { LinkedExpressionSide } from "#linked/LinkedExpressionSide";

export class EntitySide extends Entity {
  static {
    Entity.RegisterEntity({
      priority: 100,
      match: /^side$/gm,
      factory: (walker, namespace) => {
        const [{ contents }, done] = walker
          .expect("side", TokenTypeName.KeyWord)
          .extract("contents", (s, {}) => Expression.Parse(s, namespace, [";"]))
          .expect(";", TokenTypeName.Punctuation)
          .finish();

        return new EntitySide(_context(walker, done, namespace), namespace, contents);
      },
    });
  }

  readonly #namespace: string;
  readonly #contents: Expression;

  constructor(ctx: EntryContext, namespace: string, contents: Expression) {
    super(ctx);
    this.#namespace = namespace;
    this.#contents = contents;
  }

  get name() {
    return "side";
  }

  get contents() {
    return this.#contents;
  }

  linked(input: LinkedEntry | undefined, ctx: LinkerContext) {
    return ctx
      .safetyState("unsafe", this.range)
      .with("contents", (c) => this.#contents.linked(undefined, c))
      .finish(({ contents }) => new LinkedExpressionSide(this.range, contents));
  }

  search(name: string): Array<Entity> {
    return [];
  }
}
