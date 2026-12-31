import { Entity, EntityLet, LinkerContext } from "#ast";
import { Tokeniser, TokenType, TokenWalker } from "#tokeniser";
import { App } from "./App.ts";
import { MetaFunc, MetaTag, WriterApp } from "#writer";

export type BinaryData = {
  data: Buffer;
  types: Array<TokenType>;
};

export function compileCinderblock(data: Array<[string, string]>): BinaryData {
  const [{ entities }, done] = TokenWalker.start(data.flatMap(([path, text]) => new Tokeniser(path, text).tokens))
    .while(
      "entities",
      (s) => Entity.HasParser(s),
      (w) => Entity.Parse(w, ""),
    )
    .finish();

  const app = new App(entities);
  const writer_app = new WriterApp(
    app.public
      .filter((e) => e instanceof EntityLet)
      .map(
        (e) =>
          new MetaFunc(
            e.fullname,
            e.internalName,
            e.tags.map((t) => new MetaTag(t.key, t.value)),
          ),
      ),
    app.public.map((e) => e.linked(undefined, LinkerContext.Empty(app, e.name, e.unsafe))).map(([, e]) => e.func),
  );

  return {
    data: writer_app.serialise(),
    types: done.types,
  };
}
