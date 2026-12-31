console.log("Flint version:", Flint.version);

try {
  console.log("ENV HOME:", Flint.env.get("HOME"));
} catch (err) {
  console.log("Blocked as expected:", err.message);
}

try {
  const self = Flint.fs.readText("./examples/hello.js");
  console.log("Read own source length:", self.length);
} catch (err) {
  console.log("Blocked as expected:", err.message);
}
