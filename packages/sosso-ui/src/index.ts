import { fromWeb, type AppFunc, type CinderBlockBinary } from "@cinderblock-lang/sosso-runtime/web";
import { Component } from "./Component.ts";

async function Main(app: CinderBlockBinary) {
  for (const func of app.withTag("component")) {
    class Instance extends Component {
      get func(): AppFunc {
        return func;
      }

      get binary(): CinderBlockBinary {
        return app;
      }
    }

    document.customElementRegistry?.define(func.tags.component!, Instance);
    console.log(`Registered ${func.tags.component} component`);
  }
}

fromWeb(window.location.origin).then((r) => Main(r));
