try {
  Flint.fs.readText("./examples/.flint-scope-escape.tmp");
  console.error("ERROR: scoped read unexpectedly succeeded");
  std.exit(1);
} catch (err) {
  console.log("Scope escape blocked:", err.message);
}
