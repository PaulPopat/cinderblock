export function parseRunCommand(args: Array<string>) {
  const [letName, ...parameters] = args;
  if (typeof letName !== "string") {
    console.log("A let name is required");
    process.exit(1);
  }

  const parametersObject = parameters.reduce(
    (record, parameter) => {
      let [key, value] = parameter.replace("--", "").split("=");

      try {
        value = JSON.parse(value ?? "");
      } catch {}

      if (typeof value === "string" && !Number.isNaN(value)) return { ...record, [key as string]: Number.parseFloat(value) };
      return { ...record, [key as string]: value };
    },
    {} as Record<string, unknown>,
  );

  return { letName, parametersObject };
}
