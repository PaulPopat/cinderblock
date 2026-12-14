import { Inline } from "@cinderblock-lang/sosso-sdk";
import assert from "node:assert";
import test, { describe } from "node:test";

describe("parsing", () => {
  test("parses multiple arguements", () => {
    new Inline(`
      export let services_Password_Matches (original: string, _s: string) = original;
    `);
  });

  test("resolves left to right", async () => {
    const app = new Inline(`
      struct test email: string;
      export let main_export (data: test) = "email" in data ? "present" : "not present";
    `);

    const { result } = await app.binary().run("main_export", { data: { email: "hello" } });

    assert.equal(result, "present");
  });

  test("resolves access in maths", async () => {
    const app = new Inline(`
      struct test email: string;
      export let main_export (data: test) = "hello" == data.email ? "present" : "not present";
    `);

    const { result } = await app.binary().run("main_export", { data: { email: "hello" } });

    assert.equal(result, "present");
  });
});
