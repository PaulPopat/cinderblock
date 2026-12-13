# CinderBlock

Welcome to the CinderBlock programming language! This is very much in infancy but it should run well, if slowly, so you can have a go at getting your projects off of the ground with it.

## Getting Started

### Install

Cinderblock compiles to a binary representation that runs in a VM that will handle memory management and the like. Currently, the only supported runtime is `sosso` which compiles to web assembly and can be run in node. To Get started, first install the dependencies.

```Shell
npm install --save-dev @cinderblock-lang/sosso-sdk
npm install @cinderblock-lang/sosso-runtime @cinderblock-lang/sosso-std
```

### Project Setup (Main function)

It is recommended to run the app from a main function. To do this, configure your `package.json` with

```JSON
{
  "cinderblock": {
    "main": "path/to/main.ts",
    "lib_dirs": ["./ (including node_modules) is included by default"]
  }
}
```

Your main file should export a default function which will take a cinderblock binary as the first argument, from and exported functions may be called.

something.cb
```CinderBlock
export let test_entry (name: string) = "Hello " + name;
```

main.ts
```TypeScript
import type { CinderBlockBinary } from "@cinderblock-lang/sosso-runtime";

export default async function Main(app: CinderBlockBinary) {
  console.log(await app.exec("test_entry"), { name: "World" });
}
```

Then run the app inline with

```Shell
npx cinderblock app
```

Or prepare the app with 
```Shell
npx cinderblock
```

And run with
```Shell
npx cbrun app
```

### Embedding into an Existing Project

Alternatively, one may import the app into existing code by instantiating the binary directly. This requires the cinderblock code to be compiled prior to running the app.

something.cb
```CinderBlock
export let test_entry (name: string) = "Hello " + name;
```

My File
```TypeScript
import { CinderBlockBinary } from "@cinderblock-lang/sosso-runtime";

async function SayHello(name: string) {
  // The dirname would need to be the root directoy of the project 
  const app = await CinderBlockBinary.FromBinary(import.meta.dirname);
  console.log(await app.exec("test_entry"), { name });
}
```

Compile the cinderblock.
```Shell
npx cinderblock
```

You can then run your app how you normally would.

### Running directly from the CLI

No configuration is required for this method but you may include `lib_dirs` in the `package.json`.

something.cb
```CinderBlock
export let test_entry (name: string) = "Hello " + name;
```

The run the let with,

```Shell
npx cinderblock run test_entry --name="World"
```

Or prepare the app with 
```Shell
npx cinderblock
```

And run with
```Shell
npx cbrun run test_entry --name="World"
```

## Testing

One since cinderblock is functional, tests may be written by returning an object with the keys of `actual` and `expected`. These will be compared by the test runner and if they match then the test will be passed. Tests may be declared in `*.test.cb` files and they will not be compiled unless the tests are being run. As they need to be exported, they will be compiled if the file extension does not include `test`.

To declare a test, they must be tagged with the key of `test` and the value of the test name. The runner will look for any lets with the `test` tag and run the test operation on them.