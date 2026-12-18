// The TXAC decryption is the runtime's own C (runtime/src/txac.c).
fn main() {
    let src = "../../runtime/src/txac.c";
    println!("cargo:rerun-if-changed={src}");
    println!("cargo:rerun-if-changed=../../runtime/src/txac.h");
    cc::Build::new().file(src).define("X2_TXAC_NO_DIR", None).warnings(false).compile("txac");
}
