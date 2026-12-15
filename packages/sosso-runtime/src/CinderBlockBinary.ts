import CinderBlockRunner, { type MainModule } from "../CinderBlockRunner.js";
import type { AppFunc, AppMetadata } from "./AppMetadata.ts";
import { variables } from "./variables.ts";

export class CinderBlockBinary {
  static FromMemory(data: ArrayBuffer, metadata: AppMetadata, globals: Record<string, unknown>, main?: Function) {
    const result = new CinderBlockBinary(
      (async () => {
        const module = await CinderBlockRunner();
        const report = module.LoadApp(data);
        if (!report.is_success) {
          throw new Error(`ERR! CinderBlock initialise failed with error ${report.error}`);
        }

        const globals_report = module.LoadGlobals([
          ...Object.entries(globals)
            .filter(([key]) => typeof key === "string")
            .map(([key_1, value_2]) => ({
              name: key_1 as string,
              value: variables.parse(typeof value_2 === "function" ? value_2.bind(this) : value_2, result),
            })),
        ]);

        if (!globals_report.is_success) {
          throw new Error(`ERR! CinderBlock initialise failed with error ${globals_report.error}`);
        }

        return module;
      })(),
      metadata,
      main,
    );

    return result;
  }

  readonly #module: Promise<MainModule>;
  readonly #metadata: AppMetadata;
  readonly #main: Function | undefined;

  private constructor(module: Promise<MainModule>, metadata: AppMetadata, main: Function | undefined) {
    this.#module = module;
    this.#metadata = metadata;
    this.#main = main;
  }

  async run<T = unknown>(letName: string | AppFunc, args: Record<string, unknown>) {
    const module = await this.#module;
    const target = typeof letName === "object" ? letName.id : this.#metadata.funcs[letName]?.id;
    if (!target) {
      throw new Error(`Could not find name ${letName}`);
    }
    const response = await module.Run(target, variables.parse(args, this) as any);
    if (response.is_success) {
      const result = variables.extract(response.data, this) as T;
      return {
        result,
        [Symbol.dispose]() {
          module.Cleanup(response.mem);
        },
      };
    }

    const err = `ERR! CinderBlock run failed with error ${response.error}`;

    module.Cleanup(response.mem);
    throw new Error(err);
  }

  async callback<T = unknown>(func: bigint, args: Record<string, unknown>) {
    const module = await this.#module;

    const response = await module.Callback(func, variables.parse(args, this) as any);
    if (response.is_success) {
      return variables.extract(response.data, this) as T;
    }

    throw new Error(`ERR! CinderBlock run failed with error ${response.error}`);
  }

  withTag(key: string): Array<AppFunc> {
    return Object.entries(this.#metadata.funcs)
      .filter(([, funcMetadata]) => funcMetadata.tags.find((t) => t.key === key))
      .map(([funcName, funcMetadata]) => ({
        ...funcMetadata,
        name: funcName,
        tags: Object.fromEntries(funcMetadata.tags.map((t) => [t.key, t.value])),
      }));
  }

  withTagOf(key: string, value: string): Array<AppFunc> {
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
