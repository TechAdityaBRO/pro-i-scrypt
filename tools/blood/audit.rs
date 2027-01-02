use std::{env, error::Error, fs, path::{Path, PathBuf}};

const EXPECTED_COMMIT: &str = "d59c051bc1af1203b892968a2342cf1a25c38ca1";

fn count_blood_sources(dir: &Path, count: &mut usize) -> Result<(), Box<dyn Error>> {
    for entry in fs::read_dir(dir)? {
        let entry = entry?;
        let path = entry.path();
        let kind = entry.file_type()?; // file_type does not follow symlinks
        if kind.is_symlink() {
            continue;
        }
        if kind.is_dir() {
            count_blood_sources(&path, count)?;
        } else if kind.is_file() && path.extension().is_some_and(|ext| ext == "blood") {
            *count += 1;
        }
    }
    Ok(())
}

fn audit(root: &Path, expected_commit: &str) -> Result<usize, Box<dyn Error>> {
    let head = fs::read_to_string(root.join(".git/HEAD"))?;
    let actual = head.trim();
    if actual != expected_commit {
        return Err(format!("wrong upstream revision: expected {expected_commit}, got {actual}").into());
    }

    let license = fs::read_to_string(root.join("LICENSE"))?;
    if !license.starts_with("MIT License") || !license.contains("Copyright (c) 2026 Anomaly") {
        return Err("upstream MIT license or copyright notice is missing".into());
    }

    for required in ["AGENTS.md", "compiler/README.md", "compiler/syntax"] {
        if !root.join(required).exists() {
            return Err(format!("required upstream path is missing: {required}").into());
        }
    }

    let mut count = 0;
    count_blood_sources(&root.join("compiler"), &mut count)?;
    if count == 0 {
        return Err("no .blood compiler source files found".into());
    }
    Ok(count)
}

fn main() {
    let root = env::args_os().nth(1).map(PathBuf::from);
    let Some(root) = root else {
        eprintln!("usage: blood-source-audit <upstream-checkout>");
        std::process::exit(2);
    };
    match audit(&root, EXPECTED_COMMIT) {
        Ok(count) => {
            println!("Blood source audit: PASS");
            println!("Pinned commit: {EXPECTED_COMMIT}");
            println!("Compiler .blood files: {count}");
            println!("MIT license and required compiler paths: verified");
        }
        Err(error) => {
            eprintln!("Blood source audit: FAIL: {error}");
            std::process::exit(1);
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::time::{SystemTime, UNIX_EPOCH};

    struct Fixture(PathBuf);
    impl Fixture {
        fn new() -> Self {
            let nonce = SystemTime::now().duration_since(UNIX_EPOCH).unwrap().as_nanos();
            let path = env::temp_dir().join(format!("proisc-blood-audit-{}-{nonce}", std::process::id()));
            fs::create_dir_all(path.join(".git")).unwrap();
            fs::create_dir_all(path.join("compiler/syntax")).unwrap();
            fs::write(path.join(".git/HEAD"), EXPECTED_COMMIT).unwrap();
            fs::write(path.join("LICENSE"), "MIT License\nCopyright (c) 2026 Anomaly").unwrap();
            fs::write(path.join("AGENTS.md"), "guide").unwrap();
            fs::write(path.join("compiler/README.md"), "compiler").unwrap();
            fs::write(path.join("compiler/syntax/parser.blood"), "module parser").unwrap();
            Self(path)
        }
    }
    impl Drop for Fixture {
        fn drop(&mut self) { let _ = fs::remove_dir_all(&self.0); }
    }

    #[test]
    fn accepts_complete_pinned_checkout() {
        let fixture = Fixture::new();
        assert_eq!(audit(&fixture.0, EXPECTED_COMMIT).unwrap(), 1);
    }

    #[test]
    fn rejects_moved_or_unpinned_head() {
        let fixture = Fixture::new();
        fs::write(fixture.0.join(".git/HEAD"), "refs/heads/dev").unwrap();
        assert!(audit(&fixture.0, EXPECTED_COMMIT).unwrap_err().to_string().contains("wrong upstream revision"));
    }

    #[test]
    fn rejects_missing_license() {
        let fixture = Fixture::new();
        fs::write(fixture.0.join("LICENSE"), "unlicensed").unwrap();
        assert!(audit(&fixture.0, EXPECTED_COMMIT).is_err());
    }

    #[test]
    fn rejects_empty_compiler_source_tree() {
        let fixture = Fixture::new();
        fs::remove_file(fixture.0.join("compiler/syntax/parser.blood")).unwrap();
        assert!(audit(&fixture.0, EXPECTED_COMMIT).unwrap_err().to_string().contains("no .blood"));
    }
}
