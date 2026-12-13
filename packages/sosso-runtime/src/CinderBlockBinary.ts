import CinderBlockRunner, { type MainModule } from "../CinderBlockRunner.js";
import { extract, variablise, variabliseTuple } from "./variablise.ts";
import type { Variable } from "#variable";
import type { AppFunc, AppMetadata } from "./AppMetadata.ts";

export class CinderBlockBinary {
  static FromMemory(data: ArrayBuffer, metadata: AppMetadata, globals: Record<string, unknown>, main?: Function) {
    return new CinderBlockBinary(
      (async () => {
        const module = await CinderBlockRunner();
        const report = module.LoadApp(data);
        if (!report.is_success) {
          throw new Error(`ERR! CinderBlock initialise failed with error ${report.error}`);
        }

        const globals_report = module.LoadGlobals([
          ...Object.entries(globals)
            .filter(([key]) => typeof key === "string")
            .map(([key_1, value_2]) => ({ name: key_1 as string, value: variablise(typeof value_2 === "function" ? value_2.bind(this) : value_2) })),
        ]);

        if (!globals_report.is_success) {
          throw new Error(`ERR! CinderBlock initialise failed with error ${globals_report.error}`);
        }

        return module;
      })(),
      metadata,
      main,
    );
  }

  readonly #module: Promise<MainModule>;
  readonly #metadata: AppMetadata;
  readonly #main: Function | undefined;

  private constructor(module: Promise<MainModule>, metadata: AppMetadata, main: Function | undefined) {
    this.#module = module;
    this.#metadata = metadata;
    this.#main = main;
  }

  async run(letName: string | AppFunc, args: Record<string, unknown>) {
    const module = await this.#module;
    const target = typeof letName === "object" ? letName.id : this.#metadata.funcs[letName]?.id;
    if (!target) {
      throw new Error(`Could not find name ${letName}`);
    }
    const response = await module.Run(target, variabliseTuple(args));
    if (response.is_success) {
      return extract(response.data as Variable);
    }

    throw new Error(`ERR! CinderBlock run failed with error ${response.error}`);
  }

  withTag(key: string) {
    return Object.entries(this.#metadata.funcs)
      .filter(([, funcMetadata]) => funcMetadata.tags.find((t) => t.key === key))
      .map(([funcName, funcMetadata]) => ({
        ...funcMetadata,
        name: funcName,
        tags: Object.fromEntries(funcMetadata.tags.map((t) => [t.key, t.value])),
      }));
  }

  withTagOf(key: string, value: string) {
    return Object.entries(this.#metadata.funcs)
      .filter(([, funcMetadata]) => funcMetadata.tags.find((t) => t.key === key && t.value === value))
      .map(([funcName, funcMetadata]) => ({
        ...funcMetadata,
        name: funcName,
        tags: Object.fromEntries(funcMetadata.tags.map((t) => [t.key, t.value])),
      }));
  }

  get main() {
    return this.#main;
  }
}
