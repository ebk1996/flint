let blocked = false;
try {
  Flint.fs.readText("./examples/.flint-scope-escape.tmp");
} catch (err) {
  blocked = String(err.message).includes("outside --allow-read scope");
}
if (!blocked) throw new Error("Scoped filesystem read allowed a symlink escape");
console.log("Scope escape blocked.");
