// Compiles the generated tests (x2recomp <game.exe> build/lifttest/tests.c) and the
// C shim that runs them on an X2Cpu. X2_LIFTTEST_C overrides the tests' path.
use std::path::PathBuf;

fn main() {
    let root = PathBuf::from(std::env::var("CARGO_MANIFEST_DIR").unwrap()).join("../..");
    println!("cargo:rerun-if-env-changed=X2_LIFTTEST_C");
    let tests =
        std::env::var("X2_LIFTTEST_C").map(PathBuf::from).unwrap_or_else(|_| root.join("build/lifttest/tests.c"));
    if !tests.exists() {
        panic!(
            "no generated tests at {}: run `x2recomp <game.exe> build/lifttest/tests.c` first (or set X2_LIFTTEST_C)",
            tests.display()
        );
    }
    println!("cargo:rerun-if-changed={}", tests.display());
    println!("cargo:rerun-if-changed=src/shim.c");
    println!("cargo:rerun-if-changed=../../runtime/include/x2/recomp.h");
    cc::Build::new()
        .file("src/shim.c")
        .file(&tests)
        .include(root.join("runtime/include"))
        .warnings(false)
        .opt_level(1)
        .flag_if_supported("-w")
        .flag_if_supported("-fwrapv")
        .compile("lifttests");
}
