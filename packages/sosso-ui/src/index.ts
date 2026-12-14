import { fromWeb, type AppFunc, type CinderBlockBinary } from "@cinderblock-lang/sosso-runtime/web";
import { Component } from "./Component.ts";

async function Main(app: CinderBlockBinary) {
  for (const component of app.withTag("component")) {
    class Instance extends Component {
      get func(): AppFunc {
        return component;
      }

      get binary(): CinderBlockBinary {
        return app;
      }
    }

    document.customElementRegistry?.define(component.tags.component!, Instance);
  }
}

fromWeb(window.location.host).then((r) => Main(r));
