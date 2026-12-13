import { fromWeb, type CinderBlockBinary } from "@cinderblock-lang/sosso-runtime/web";

async function Main(app: CinderBlockBinary) {
  const root = document.getElementById("sosso-ui");

  const main = await app.run("main", {});
}

fromWeb(window.location.host).then((r) => Main(r));
