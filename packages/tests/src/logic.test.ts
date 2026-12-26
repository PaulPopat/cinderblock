import test, { describe } from "node:test";
import { Inline } from "@cinderblock-lang/sosso-sdk";
import assert from "node:assert";

describe("logic", () => {
  test("it accesses lets from before", async () => {
    const code = new Inline(`
      export let test_let = internal_let;
      let internal_let = "hello";
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, "hello");
  });

  test("return a function to javascript", async () => {
    const code = new Inline(`
      export let test_let = (let (_s: string) = "Hello " + _s);
    `);
    const result = await code.binary().run("test_let", {});
    const final = await (result as any)({ _s: "Paul" });
    assert.equal(final, "Hello Paul");
  });

  test("empty string comparison", async () => {
    const code = new Inline(`
      export let test_let = "test" != "";
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, true);
  });

  test("empty string to empty string comparison", async () => {
    const code = new Inline(`
      export let test_let = "" != "";
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, false);
  });

  test("only calculates a let with no arguments once", async () => {
    let total = 1;
    const code = new Inline(
      `
        extern get_total (): int;
        export let test_let =
            let internal_let = {} -> get_total;
          internal_let + internal_let;
      `,
    );
    const result = await code
      .binary({
        get_total: () => total++,
      })
      .run("test_let", {});
    assert.equal(result, 2);
  });

  test("adds strings in the correct order", async () => {
    const code = new Inline(`
      export let test_let = "hello" + "." + "world";
    `);
    const result = await code.binary().run("test_let", {});
    assert.equal(result, "hello.world");
  });

  test("memory leaks", async () => {
    const code = new Inline(`
      export let test_let (_s: string) = "hello" + "." + _s;
    `);

    const binary = code.binary();
    for (let i = 0; i < 1000; i++) {
      const result = await binary.run("test_let", { _s: "world" });
      assert.equal(result, "hello.world");
    }
  });

  test("only parses the right of an && when needed", async () => {
    const code = new Inline(`
      struct Input value: bool;
      export let test_let (input: Input) = false && input.value;
    `);
    const result = await code.binary().run("test_let", { input: { value: "I am not a boolean" } });
    assert.equal(result, false);
  });

  test("can see the args of a parent let", async () => {
    const code = new Inline(`
      export let test_let (value: string) =
          let internal = value;
        internal;
    `);
    const result = await code.binary().run("test_let", { value: "hello.world" });
    assert.equal(result, "hello.world");
  });

  test("resolves use statements in a namespace", async () => {
    const code = new Inline(
      `
        let internal_item = "hello";
        namespace test {
          use internal;

          export let test = item + item;
        }
      `,
    );
    const result = await code.binary().run("test_test", {});
    assert.equal(result, "hellohello");
  });

  test("resolves nested namespaces", async () => {
    const code = new Inline(
      `
        namespace internal {
          let item = "hello";
        }

        namespace test {
          use internal;

          export let test = item + item;
        }
      `,
    );
    const result = await code.binary().run("test_test", {});
    assert.equal(result, "hellohello");
  });

  test("resolves nested namespaces with the same start", async () => {
    const code = new Inline(
      `
        namespace thing_internal {
          let item = "hello";
        }

        namespace thing_test {
          export let test = internal_item + internal_item;
        }
      `,
    );
    const result = await code.binary().run("thing_test_test", {});
    assert.equal(result, "hellohello");
  });

  test("partial pipe", async () => {
    const code = new Inline(
      `
        let multiple (left: string, right: string) = left + " " + right;

        export let result_entry =
            let partial = { left = "hello" } -> multiple;
          { right = "world" } -> partial;
      `,
    );
    const result = await code.binary().run("result_entry", {});
    assert.equal(result, "hello world");
  });

  test("maths between two types", async () => {
    const code = new Inline(
      `
        export let result = 2 + 2.0f;
      `,
    );
    const result = await code.binary().run("result", {});
    assert.equal(result, 4);
  });

  test("struct referencing error case 1", async () => {
    const code = new Inline(
      `
        namespace cinder_utils {
          struct Location
            file: string
            line: int
            character: int
          ;
        }

        namespace cinder_utils {
          struct Range
            from: Location
            to: Location
          ;

          export let range_within (_s: Range, potential: Location) =
            (potential.file != _s.from.file) || (potential.line < _s.from.line) || (potential.line > _s.to.line)
              ? false
              : _s.from.line == _s.to.line
              ? (potential.character >= _s.from.character) && (potential.character <= _s.to.character)
              : (potential.line != _s.from.line) && (potential.line != _s.to.line)
              ? true
              : potential.line == _s.from.line
              ? potential.character >= _s.from.character
              : potential.character <= _s.to.character;
        }
      `,
    );
    const result = await code.binary().run("cinder_utils_range_within", {
      _s: {
        from: {
          file: "test",
          line: 1,
          character: 0,
        },
        to: {
          file: "test",
          line: 5,
          character: 0,
        },
      },
      potential: {
        file: "test",
        line: 2,
        character: 0,
      },
    });
    assert.equal(result, true);
  });

  test("parallel use statements", async () => {
    const code = new Inline(
      `
        let internal_test = "hello world";
        namespace my {
          use internal;
          use other;

          export let result = test;
        }
      `,
    );
    const result = await code.binary().run("my_result", {});
    assert.equal(result, "hello world");
  });

  test("pattern match on an array index", async () => {
    const code = new Inline(
      `
        export let my_test (input: string[]) =
          input @ 1 |
            let (_s: string) = "i exist";
            let (_s: null) = "i do not exist";
        ;
      `,
    );
    const result = await code.binary().run("my_test", { input: ["hello", "world"] });
    assert.equal(result, "i exist");
  });

  test("infering struct args", async () => {
    const code = new Inline(
      `
        struct entry (T)
          key: string
          value: T
        ;

        let get_value (_s: entry (T: infer R)): R = _s.value;

        export let my_test =
          ({ key = "test", value = { item = "value" } } --> get_value)
          .item
        ;
      `,
    );
    const result = await code.binary().run("my_test", {});
    assert.equal(result, "value");
  });

  test("deep inference", async () => {
    const code = new Inline(
      `
        namespace std_array {
          let select (selector: (_s: infer T): infer TResult, _s: T[]): TResult[] =
              let internal (index: int, current: TResult[]): TResult[] =
                _s @ index |
                  let (_s: T) =
                    {
                      current = current ++ (_s --> selector),
                      index = index + 1,
                    }
                    -> internal,
                  let (_s: null) = current
              ;

            { index = 0, current = [] as TResult[] } -> internal
          ;

          export let simple_test =
            {
              selector = let (_s: int) = _s + 1,
              _s = [1, 2, 3],
            }
            -> select
          ;
        }
      `,
    );
    const result = await code.binary().run("std_array_simple_test", {});
    assert.deepEqual(result, [2, 3, 4]);
  });
});
