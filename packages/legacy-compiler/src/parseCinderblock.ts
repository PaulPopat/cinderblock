import { Entity } from "#ast";
import { Tokeniser, TokenWalker } from "#tokeniser";

export function parseCinderblock(data: Array<[string, string]>) {
  const [{ entities }, done] = TokenWalker.start(data.flatMap(([path, text]) => new Tokeniser(path, text).tokens))
    .while(
      "entities",
      (s) => Entity.HasParser(s),
      (w) => Entity.Parse(w, ""),
    )
    .finish();

  return {
    entities,
    types: done.types,
  };
}
