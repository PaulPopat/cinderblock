import test, { describe } from "node:test";
import { Inline } from "@cinderblock-lang/sosso-sdk";
import assert from "node:assert";

describe("syntax", () => {
  test("it resolves a let", async () => {
    const code = new Inline('export let test_let = "hello";');
    const result = await code.binary().run("test_let", {});
    assert.equal(result, "hello");
  });

  test("side effects", async () => {
    const code = new Inline(`
      extern count(_s: int): int;
      unsafe let has_side_effect = 
          side 2i --> count;
        "hello";
      export unsafe let test_let = has_side_effect;
    `);
    let count = 0;
    const result = await code
      .binary({
        count: (props: { _s: number }) => {
          count += props._s;
        },
      })
      .run("test_let", {});
    assert.equal(result, "hello");
  });

  test("embedded xml", async () => {
    const code = new Inline(`
      let mytag = "test-tag";
      export let test_let = <mytag test="name">"I am text"</>;
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, { _s: "test-tag", att: [{ key: "test", value: "name" }], sub: ["I am text"] });
  });

  test("embedded xml string tag", async () => {
    const code = new Inline(`
      export let test_let = <"mytag" test="name">"I am text"</>;
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, { _s: "mytag", att: [{ key: "test", value: "name" }], sub: ["I am text"] });
  });

  test("embedded xml self closing", async () => {
    const code = new Inline(`
      let mytag = "test-tag";
      export let test_let = <mytag test="name" />;
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, { _s: "test-tag", att: [{ key: "test", value: "name" }], sub: [] });
  });

  test("embedded xml att expressions", async () => {
    const code = new Inline(`
      let mytag = "test-tag";
      export let test_let = <mytag test=("Hello " + "World")>"I am text"</>;
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, { _s: "test-tag", att: [{ key: "test", value: "Hello World" }], sub: ["I am text"] });
  });

  test("embedded xml child expressions", async () => {
    const code = new Inline(`
      let mytag = "test-tag";
      export let test_let = <mytag test="name">("This is " + "a test expression")</>;
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, { _s: "test-tag", att: [{ key: "test", value: "name" }], sub: ["This is a test expression"] });
  });

  test("embedded xml child elements", async () => {
    const code = new Inline(`
      let mytag = "test-tag";
      export let test_let =
        <mytag test="name">
          "This is text"
          <mytag>"data"</>
          "Hello"
        </>
      ;
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, {
      _s: "test-tag",
      att: [{ key: "test", value: "name" }],
      sub: ["This is text", { _s: "test-tag", att: [], sub: ["data"] }, "Hello"],
    });
  });

  test("uses a namespace", async () => {
    const code = new Inline('namespace test { export let name = "hello"; }');
    const result = await code.binary().run("test_name", {});
    assert.equal(result, "hello");
  });

  test("tags a let", async () => {
    const code = new Inline('export let [key="test value"] test_let = "hello";');
    const found = code.binary().withTag("key");
    assert.equal(found.length, 1);
  });

  test("it references another let", async () => {
    const code = new Inline(`
      let internal_test = "hello";
      export let test_let = internal_test;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, "hello");
  });

  test("inline let", async () => {
    const code = new Inline(`
      export let test_let = "hello " + ("world" --> (let (_s: string) = _s));
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, "hello world");
  });

  test("inline let with internal lets", async () => {
    const code = new Inline(`
      export let test_let = "hello " + ("world" --> (let (_s: string) = let result = _s; result));
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, "hello world");
  });

  test("returns an array", async () => {
    const code = new Inline(`
      export let test_let = ["hello", "world"];
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, ["hello", "world"]);
  });

  test("returns an array with a trailing comma", async () => {
    const code = new Inline(`
      export let test_let = ["hello", "world",];
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, ["hello", "world"]);
  });

  test("returns an empty array", async () => {
    const code = new Inline(`
      export let test_let = [];
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, []);
  });

  test("returns an empty array with a gap", async () => {
    const code = new Inline(`
      export let test_let = [ ];
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, []);
  });

  test("returns a tuple", async () => {
    const code = new Inline(`
      export let test_let = {test="hello", world=123};
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, { test: "hello", world: 123 });
  });

  test("tuple spread", async () => {
    const code = new Inline(`
      let part_one = {test="hello"};
      let part_two = {world=123};
      export let test_let = {...part_one, ...part_two};
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, { test: "hello", world: 123 });
  });

  test("tuple spread on struct", async () => {
    const code = new Inline(`
      struct part_two_data
        world: int
      ;
      let part_one = {test="hello"};
      let part_two: part_two_data = {world=123};
      export let test_let = {...part_one, ...part_two};
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, { test: "hello", world: 123 });
  });

  test("returns a tuple with a trailing comma", async () => {
    const code = new Inline(`
      export let test_let = {test="hello", world=123,};
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, { test: "hello", world: 123 });
  });

  test("returns a tuple with string property names", async () => {
    const code = new Inline(`
      export let test_let = {"test-name"="hello", world=123};
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, { "test-name": "hello", world: 123 });
  });

  test("returns an empty tuple", async () => {
    const code = new Inline(`
      export let test_let = {};
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, {});
  });

  test("accesses a tuple", async () => {
    const code = new Inline(`
      let internal_item = {test="hello", world=123};
      export let test_let = internal_item.test;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, "hello");
  });

  test("adds to an array", async () => {
    const code = new Inline(`
      export let test_let (input: string[]) = input ++ "hello";
    `);
    const result = await code.binary().run("test_let", { input: ["something"] });
    assert.deepEqual(result, ["something", "hello"]);
  });

  test("resolves a bool false", async () => {
    const code = new Inline(`
      export let test_let = false;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, false);
  });

  test("resolves a bool true", async () => {
    const code = new Inline(`
      export let test_let = true;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, true);
  });

  test("resolves a float", async () => {
    const code = new Inline(`
      export let test_let = 123.123;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal((result as number).toFixed(3), "123.123");
  });

  test("resolves a float indicated", async () => {
    const code = new Inline(`
      export let test_let = 123.123f;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal((result as number).toFixed(3), "123.123");
  });

  test("resolves a int", async () => {
    const code = new Inline(`
      export let test_let = 123;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 123);
  });

  test("resolves a int indicated", async () => {
    const code = new Inline(`
      export let test_let = 123i;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 123);
  });

  test("resolves a string", async () => {
    const code = new Inline(`
      export let test_let = "hello world";
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, "hello world");
  });

  test("strings with escaped characters", async () => {
    const code = new Inline(`
      export let test_let = "^\\"[^\\"]*\\"?$";
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, '^"[^"]*"?$');
  });

  test("empty string", async () => {
    const code = new Inline(`
      export let test_let = "";
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, "");
  });

  test("performs an addition", async () => {
    const code = new Inline(`
      export let test_let = 1 + 2;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 3);
  });

  test("performs a divide", async () => {
    const code = new Inline(`
      export let test_let = 4 / 2;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 2);
  });

  test("performs an equality check", async () => {
    const code = new Inline(`
      export let test_let = 4 == 2;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, false);
  });

  test("performs an greater than", async () => {
    const code = new Inline(`
      export let test_let = 4 > 2;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, true);
  });

  test("performs an greater than or equal to", async () => {
    const code = new Inline(`
      export let test_let = 4 >= 4;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, true);
  });

  test("performs an in operation", async () => {
    const code = new Inline(`
      let something = {hello = "world"};
      export let test_let = "hello" in something;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, true);
  });

  test("performs an in operation that is false", async () => {
    const code = new Inline(`
      let something = {hello = "world"};
      export let test_let = "test" in something;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, false);
  });

  test("performs an less than", async () => {
    const code = new Inline(`
      export let test_let = 4 < 2;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, false);
  });

  test("performs an less than or equal to", async () => {
    const code = new Inline(`
      export let test_let = 4 <= 4;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, true);
  });

  test("performs a multiplication", async () => {
    const code = new Inline(`
      export let test_let = 4 * 4;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 16);
  });

  test("performs a not equal", async () => {
    const code = new Inline(`
      export let test_let = 4 != 4;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, false);
  });

  test("performs an or", async () => {
    const code = new Inline(`
      export let test_let = false || true;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, true);
  });

  test("performs a subtract", async () => {
    const code = new Inline(`
      export let test_let = 4 - 2;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 2);
  });

  test("performs a pipe", async () => {
    const code = new Inline(`
      let pipeable (test: int) = test + 2;
      export let test_let = {test = 2} -> pipeable;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 4);
  });

  test("performs a pipe of a basic", async () => {
    const code = new Inline(`
      let pipeable (_s: int) = _s + 2;
      export let test_let = 2 --> pipeable;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 4);
  });

  test("performs a ternary operation", async () => {
    const code = new Inline(`
      export let test_let = true ? "hello" : "world";
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, "hello");
  });

  test("struct reference", async () => {
    const code = new Inline(`
      struct mystruct value: int;
      let pipeable (test: mystruct) = test.value + 2;
      export let test_let = {test = {value = 2}} -> pipeable;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 4);
  });

  test("struct extension", async () => {
    const code = new Inline(`
      struct otherstruct  value: int;
      struct mystruct : otherstruct;
      let pipeable (test: mystruct) = test.value + 2;
      export let test_let = {test = {value = 2}} -> pipeable;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 4);
  });

  test("unknown arg", async () => {
    const code = new Inline(`
      struct data value: int ;
      let pipeable (test) = (test as data).value + 2;
      export let test_let = {test = {value = 2}} -> pipeable;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 4);
  });

  test("tuple arg", async () => {
    const code = new Inline(`
      let pipeable (test: struct value: int ;) = test.value + 2;
      export let test_let = {test = {value = 2}} -> pipeable;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 4);
  });

  test("tuple direct pipe", async () => {
    const code = new Inline(`
      let pipeable (_s: struct value: int ;) = _s.value + 2;
      export let test_let = {value = 2} --> pipeable;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 4);
  });

  test("type union", async () => {
    const code = new Inline(`
      let final (test: struct value: int ;) = test.value + 2;
      let pipeable (test: struct value: int ; | struct value: float ;) = {test = test as struct value: int ;} -> final;
      export let test_let = {test = {value = 2}} -> pipeable;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 4);
  });

  test("type intersection", async () => {
    const code = new Inline(`
      let final (test: struct value: int ;) = test.value + 2;
      let pipeable (test: struct value: int ; & struct another: float ;) = {test = test} -> final;
      export let test_let = {test = {value = 2, another = 2}} -> pipeable;
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, 4);
  });

  test("pattern match", async () => {
    const code = new Inline(`
      struct test
        value: string
      ;

      export let test_let (arg: unknown) = arg |
        let (_s: int) = _s,
        let (_s: test) = _s.value
      ;
    `);
    const result = await code.binary().run("test_let", { arg: { value: "hello world" } });
    assert.equal(result, "hello world");
  });

  test("string literal pattern match", async () => {
    const code = new Inline(`
      struct test
        value: string
      ;

      export let test_let (arg: unknown) = arg |
        let (_s: "hello") = _s + " test",
        let (_s: "world") = _s
      ;
    `);
    const result = await code.binary().run("test_let", { arg: "hello" });
    assert.equal(result, "hello test");
  });

  test("array index", async () => {
    const code = new Inline(`
      export let test_let (arg: unknown[]) = arg@2;
    `);
    const result = await code.binary().run("test_let", { arg: [0, 1, 2, 3, 4] });
    assert.equal(result, 2);
  });

  test("array index out of range", async () => {
    const code = new Inline(`
      export let test_let (arg: unknown[]) = arg@2;
    `);
    const result = await code.binary().run("test_let", { arg: [] });
    assert.equal(result, null);
  });

  test("piping one tuple into another", async () => {
    const code = new Inline(`
      export let test_let = { hello = "world" } -> { test = "data" };
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, { hello: "world", test: "data" });
  });

  test("direct piping one tuple into another", async () => {
    const code = new Inline(`
      export let test_let = { hello = "world" } --> { test = "data" };
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, { _s: { hello: "world" }, test: "data" });
  });

  test("infer type", async () => {
    const code = new Inline(`
      let internal_let (_s: infer T): T = _s;
      export let test_let = ({ hello = "world" } --> internal_let).hello;
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, "world");
  });

  test("struct args", async () => {
    const code = new Inline(`
      struct test (T) entry: T ;
      let internal_let (_s: test(T: string)) = _s.entry;
      export let test_let = { entry = "world" } --> internal_let;
    `);
    const result = await code.binary().run("test_let", {});
    assert.deepEqual(result, "world");
  });
});
