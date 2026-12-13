import type { CinderBlockBinary } from "@cinderblock-lang/sosso-runtime";
import http from "node:http";
import fs from "fs/promises";

type Handler = {
  method: string;
  path: RegExp;
  handler: (request: http.IncomingMessage, response: http.ServerResponse, matches: Array<string>, url: URL) => Promise<void>;
};

export default async function Main(this: CinderBlockBinary) {
  let handlers: Array<Handler> = [];
  for (const handler of this.withTag("method")) {
    const method = handler.tags.method;
    const path = handler.tags.path;

    if (typeof method !== "string" || typeof path !== "string") {
      continue;
    }

    const parts = path.split("/").filter((p) => !!p);
    const parameters = parts.filter((p) => p.startsWith(":")).map((p) => p.replace(":", ""));

    const regexp = new RegExp("\\/" + parameters.map((part) => (part.startsWith(":") ? "([^\\/]+)" : RegExp.escape(part))).join("\\/"), "gm");

    handlers.push({
      method,
      path: regexp,
      handler: async (request, response, matches, url) => {
        const params = Object.fromEntries(parameters.map((p, i) => [p, matches[i]]));
        for (const [key, value] of url.searchParams) {
          params[key] = value;
        }

        const body = request.headers["content-type"]?.includes("application/json")
          ? new Promise<any>((resolve, reject) => {
              let body = "";
              request.on("data", (chunk) => (body += chunk));
              request.on("end", () => resolve(JSON.parse(body)));
              request.on("error", (err) => reject(err));
            })
          : undefined;

        const result: any = await this.run(handler, {
          params,
          body,
          headers: request.headers,
        });

        response.statusCode = result.status;
        for (const [key, value] of Object.entries(result.headers ?? {})) {
          response.setHeader(key, value as any);
        }

        response.write(JSON.stringify(result.data), () => response.end());
      },
    });
  }

  http
    .createServer(async (request, response) => {
      for (const { method, path, handler } of handlers) {
        if (method.toLowerCase() !== request.method?.toLowerCase()) {
          continue;
        }

        const url = new URL(`http://${process.env.HOST ?? "localhost"}${request.url}`);
        const [match] = [...(url.pathname.matchAll(path) ?? [])];
        if (!match) {
          continue;
        }

        handler(request, response, match.slice(1), url);
      }
    })
    .listen(8080, () => console.log(`Server listening on port 8080`));
}
