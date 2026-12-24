import type { PipeableResult } from "#build";
import { Parsers } from "./variable/index.ts";

export const variables = Parsers.Empty
  // bool
  .with(
    2,
    (i) => typeof i === "boolean",
    (input) => input,
    (input) => input,
  )
  // float
  .with(
    3,
    (input): input is number => typeof input === "number" && input % 1 !== 0,
    (input) => input,
    (input) => input,
  )
  // int
  .with(
    4,
    (input): input is number => typeof input === "number" && input % 1 === 0,
    (input) => input,
    (input) => input,
  )
  // long
  .with(
    8,
    (input): input is bigint => typeof input === "bigint",
    (input) => input,
    (input) => input,
  )
  // null
  .with(
    5,
    (input): input is null | undefined => input == null,
    () => null,
    () => null,
  )
  // string
  .with(
    6,
    (input): input is string => typeof input === "string",
    (input) => input,
    (input) => input,
  )
  // array
  .with(
    0,
    (input): input is Array<unknown> => typeof input === "object" && Array.isArray(input),
    (input, app): any => input.map((i) => variables.parse(i, app)),
    (input: Array<any>, app): any => input.map((i) => variables.extract(i, app)),
  )
  // tuple
  .with(
    10,
    (input): input is Object => typeof input === "object",
    (input, app): any => Object.entries(input).map(([name, value]) => ({ name, value: variables.parse(value, app) })),
    (input: any, app): any => Object.fromEntries(input.map((d: any) => [d.name, variables.extract(d.value, app)])),
  )
  // pipaeble
  .with(
    1,
    (input): input is Function => typeof input === "function",
    (input, app): any =>
      async (args: any) =>
        variables.parse(await input(variables.extract(args, app)), app),
    (input: PipeableResult, app): any =>
      async (args: Record<string, unknown>) => {
        const response = await input.invoke(variables.parse(args, app));
        if (response.is_success) {
          return variables.extract(response.data, app);
        }

        throw new Error(`ERR! CinderBlock run failed with error ${response.error}`);
      },
  );
