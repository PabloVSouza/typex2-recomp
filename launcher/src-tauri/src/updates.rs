//! New launcher releases on GitHub: a release build looks at the latest stable release; a
//! release-candidate build at every recent release, candidates included. The launcher downloads
//! nothing itself: it shows the notes and has the browser download this system's file from the
//! release, or opens the release page when the release has none for it.
use reqwest::StatusCode;
use semver::Version;
use serde::{Deserialize, Serialize};
use std::{cmp::Ordering, time::Duration};
use tauri_plugin_opener::OpenerExt;

const LATEST: &str = "https://api.github.com/repos/PabloVSouza/typex2-recomp/releases/latest";
/// Recent releases, candidates included, newest first (drafts are not listed publicly).
const LIST: &str = "https://api.github.com/repos/PabloVSouza/typex2-recomp/releases?per_page=20";
const RELEASE_PAGE: &str = "https://github.com/PabloVSouza/typex2-recomp/releases/tag/";
const DOWNLOAD: &str = "https://github.com/PabloVSouza/typex2-recomp/releases/download/";
const MAX_RESPONSE: usize = 512 * 1024;

/// This system's file of a release, by the names release.yml gives them; none for a system without
/// a build. `portable`: the Windows copy runs from the portable zip; `appimage`: the Linux copy is
/// an AppImage (else the .deb).
fn file_name(os: &str, arch: &str, portable: bool, appimage: bool, version: &Version) -> Option<String> {
    let suffix = match (os, arch) {
        ("macos", "aarch64") => "macOS_Apple_Silicon.dmg",
        ("android", "aarch64") => return Some("typex2-android.apk".into()),
        // Windows on ARM runs the x64 build
        ("windows", _) if portable => "x64-portable.zip",
        ("windows", _) => "x64-setup.exe",
        ("linux", "x86_64") if appimage => "amd64.AppImage",
        ("linux", "x86_64") => "amd64.deb",
        _ => return None,
    };
    Some(format!("Type.X.Recomp_{version}_{suffix}"))
}

type FileName = fn(&Version) -> Option<String>;

fn this_file(version: &Version) -> Option<String> {
    let appimage = std::env::var_os("APPIMAGE").is_some() || !std::path::Path::new("/usr/bin/dpkg").exists();
    #[cfg(not(target_os = "android"))]
    let portable = crate::datadir::is_portable();
    #[cfg(target_os = "android")]
    let portable = false; // no data folder choice on Android (datadir.rs is desktop only)
    file_name(std::env::consts::OS, std::env::consts::ARCH, portable, appimage, version)
}

#[derive(Deserialize)]
struct GithubAsset {
    name: String,
}

#[derive(Deserialize)]
struct GithubRelease {
    tag_name: String,
    draft: bool,
    prerelease: bool,
    #[serde(default)]
    body: Option<String>,
    #[serde(default)]
    assets: Vec<GithubAsset>,
}

impl GithubRelease {
    /// Whether the release has `name` (older candidates named their files differently).
    fn has(&self, name: Option<String>) -> bool {
        name.is_some_and(|n| self.assets.iter().any(|a| a.name == n))
    }
}

#[derive(Debug, Serialize)]
pub struct ReleaseInfo {
    version: String,
    tag: String,
    newer: bool,
    notes: String,
    /// The release has this system's file: Download fetches it, else the release page opens.
    download: bool,
}

/// The installed launcher's version: the tag a release build was made from (`X2_RELEASE_TAG`, set
/// by release.yml), which names a candidate (`v0.2.0-rc.1`) where the version files carry only the
/// release's number; otherwise the crate's.
pub fn installed_version() -> &'static str {
    option_env!("X2_RELEASE_TAG")
        .map(|tag| tag.strip_prefix('v').unwrap_or(tag))
        .filter(|v| Version::parse(v).is_ok())
        .unwrap_or(env!("CARGO_PKG_VERSION"))
}

fn is_candidate(installed: &str) -> bool {
    Version::parse(installed).is_ok_and(|v| !v.pre.is_empty())
}

fn stable_version(tag: &str) -> Result<Version, String> {
    let v = Version::parse(tag.strip_prefix('v').unwrap_or(tag)).map_err(|_| "The release tag is not a version.".to_string())?;
    if !v.pre.is_empty() {
        return Err("The release tag is a prerelease.".into());
    }
    Ok(v)
}

fn decode_latest(status: StatusCode, body: &[u8], current: &str, file: FileName) -> Result<Option<ReleaseInfo>, String> {
    if status == StatusCode::NOT_FOUND {
        return Ok(None); // no release yet
    }
    if !status.is_success() {
        return Err(format!("GitHub answered HTTP {status}."));
    }
    let release: GithubRelease = serde_json::from_slice(body).map_err(|_| "GitHub sent an invalid answer.".to_string())?;
    if release.draft || release.prerelease {
        return Ok(None);
    }
    let version = stable_version(&release.tag_name)?;
    let installed = Version::parse(current).map_err(|_| "The installed version is invalid.".to_string())?;
    Ok(Some(ReleaseInfo {
        newer: version.cmp_precedence(&installed) == Ordering::Greater,
        version: version.to_string(),
        download: release.has(file(&version)),
        tag: release.tag_name,
        notes: release.body.unwrap_or_default(),
    }))
}

/// A candidate's check: the highest release listed, candidates included.
fn decode_list(status: StatusCode, body: &[u8], current: &str, file: FileName) -> Result<Option<ReleaseInfo>, String> {
    if !status.is_success() {
        return Err(format!("GitHub answered HTTP {status}."));
    }
    let releases: Vec<GithubRelease> = serde_json::from_slice(body).map_err(|_| "GitHub sent an invalid answer.".to_string())?;
    let installed = Version::parse(current).map_err(|_| "The installed version is invalid.".to_string())?;
    let newest = releases
        .into_iter()
        .filter(|r| !r.draft)
        .filter_map(|r| Some((Version::parse(r.tag_name.strip_prefix('v')?).ok()?, r)))
        .max_by(|a, b| a.0.cmp_precedence(&b.0));
    Ok(newest.map(|(version, r)| ReleaseInfo {
        newer: version.cmp_precedence(&installed) == Ordering::Greater,
        version: version.to_string(),
        download: r.has(file(&version)),
        tag: r.tag_name,
        notes: r.body.unwrap_or_default(),
    }))
}

/// The system's certificate store, except on Android: there reqwest's platform verifier needs
/// Java-side setup the app does not do, so the client trusts Mozilla's root set instead.
pub(crate) fn root_certs(b: reqwest::ClientBuilder) -> reqwest::ClientBuilder {
    #[cfg(target_os = "android")]
    return b.tls_certs_only(webpki_root_certs::TLS_SERVER_ROOT_CERTS.iter().filter_map(|c| reqwest::Certificate::from_der(c).ok()));
    #[cfg(not(target_os = "android"))]
    b
}

#[tauri::command]
pub async fn check_release()-> Result<Option<ReleaseInfo>, String> {
    let installed = installed_version();
    let candidate = is_candidate(installed);
    let client = root_certs(reqwest::Client::builder())
        .https_only(true)
        .redirect(reqwest::redirect::Policy::none())
        .connect_timeout(Duration::from_secs(5))
        .timeout(Duration::from_secs(10))
        .user_agent(concat!("typex2-launcher/", env!("CARGO_PKG_VERSION")))
        .build()
        .map_err(|e| e.to_string())?;
    let mut response = client
        .get(if candidate { LIST } else { LATEST })
        .header("Accept", "application/vnd.github+json")
        .send()
        .await
        .map_err(|e| e.to_string())?;
    let status = response.status();
    let decode = if candidate { decode_list } else { decode_latest };
    if !status.is_success() {
        return decode(status, &[], installed, this_file);
    }
    let mut body = Vec::new();
    while let Some(chunk) = response.chunk().await.map_err(|e| e.to_string())? {
        if chunk.len() > MAX_RESPONSE - body.len() {
            return Err("GitHub's answer is too large.".into());
        }
        body.extend_from_slice(&chunk);
    }
    decode(status, &body, installed, this_file)
}

/// A release's page: the tag must be a whole version (a stable one, unless this build is a
/// candidate), so the link cannot leave the project's release pages.
fn checked_tag(tag: &str, candidate: bool) -> Result<Version, String> {
    if candidate {
        Version::parse(tag.strip_prefix('v').ok_or("The release tag is not a version.")?)
            .map_err(|_| "The release tag is not a version.".to_string())
    } else {
        stable_version(tag)
    }
}

fn release_url(tag: &str, candidate: bool) -> Result<String, String> {
    checked_tag(tag, candidate)?;
    Ok(format!("{RELEASE_PAGE}{tag}"))
}

/// The address of this system's file of a release: its name is made here, never by the web view.
fn download_url(tag: &str, candidate: bool, file: FileName) -> Result<String, String> {
    let version = checked_tag(tag, candidate)?;
    let name = file(&version).ok_or("There is no download for this system.")?;
    Ok(format!("{DOWNLOAD}{tag}/{name}"))
}

#[tauri::command]
pub fn open_release(app: tauri::AppHandle, tag: String) -> Result<(), String> {
    let url = release_url(&tag, is_candidate(installed_version()))?;
    app.opener().open_url(url, None::<&str>).map_err(|e| e.to_string())
}

/// Has the browser download this system's file of the release.
#[tauri::command]
pub fn download_release(app: tauri::AppHandle, tag: String) -> Result<(), String> {
    let url = download_url(&tag, is_candidate(installed_version()), this_file)?;
    app.opener().open_url(url, None::<&str>).map_err(|e| e.to_string())
}

#[cfg(test)]
mod tests {
    use super::*;

    fn mac(v: &Version) -> Option<String> {
        file_name("macos", "aarch64", false, false, v)
    }

    fn release(tag: &str) -> Vec<u8> {
        serde_json::to_vec(&serde_json::json!({"tag_name": tag, "draft": false, "prerelease": false})).unwrap()
    }

    #[test]
    fn newer_by_version_precedence() {
        for (tag, current, newer) in [
            ("v0.1.1", "0.1.0", true),
            ("v0.10.0", "0.9.0", true),
            ("v0.1.0", "0.1.1", false),
            ("v0.1.0", "0.1.0", false),
            ("v0.1.0", "0.1.0-rc.3", true),
        ] {
            assert_eq!(decode_latest(StatusCode::OK, &release(tag), current, mac).unwrap().unwrap().newer, newer, "{tag} vs {current}");
        }
    }

    #[test]
    fn drafts_prereleases_and_failures() {
        for flag in ["draft", "prerelease"] {
            let mut v: serde_json::Value = serde_json::from_slice(&release("v0.2.0")).unwrap();
            v[flag] = true.into();
            assert!(decode_latest(StatusCode::OK, &serde_json::to_vec(&v).unwrap(), "0.1.0", mac).unwrap().is_none());
        }
        assert!(decode_latest(StatusCode::NOT_FOUND, &[], "0.1.0", mac).unwrap().is_none());
        for status in [StatusCode::FORBIDDEN, StatusCode::TOO_MANY_REQUESTS, StatusCode::INTERNAL_SERVER_ERROR] {
            assert!(decode_latest(status, &[], "0.1.0", mac).is_err());
        }
        for body in [b"{}".to_vec(), release("latest"), release("v0.2.0-beta")] {
            assert!(decode_latest(StatusCode::OK, &body, "0.1.0", mac).is_err());
        }
    }

    #[test]
    fn candidates_see_newer_candidates_and_the_final_release() {
        let list = |rs: &[(&str, bool)]| {
            serde_json::to_vec(
                &rs.iter()
                    .map(|(tag, draft)| serde_json::json!({"tag_name": tag, "draft": draft, "prerelease": tag.contains('-')}))
                    .collect::<Vec<_>>(),
            )
            .unwrap()
        };
        let newest = |rs: &[(&str, bool)], cur: &str| decode_list(StatusCode::OK, &list(rs), cur, mac).unwrap().map(|r| (r.tag, r.newer));
        assert_eq!(newest(&[("v0.2.0", false), ("v0.2.0-rc.2", false)], "0.2.0-rc.2"), Some(("v0.2.0".into(), true)));
        assert_eq!(newest(&[("v0.2.0-rc.3", false), ("v0.1.0", false)], "0.2.0-rc.2"), Some(("v0.2.0-rc.3".into(), true)));
        assert_eq!(newest(&[("v0.2.0-rc.2", false)], "0.2.0-rc.2"), Some(("v0.2.0-rc.2".into(), false)));
        assert_eq!(newest(&[("v1.0.0", true), ("latest", false)], "0.2.0-rc.2"), None);
        assert!(is_candidate("0.2.0-rc.2") && !is_candidate("0.2.0"));
    }

    #[test]
    fn links_stay_on_the_release_pages() {
        assert_eq!(release_url("v0.1.1", false).unwrap(), format!("{RELEASE_PAGE}v0.1.1"));
        for tag in ["https://example.com", "../../evil", "v0.1.1?x=1", "v0.1.1/evil", "v0.1.1-rc.1"] {
            assert!(release_url(tag, false).is_err(), "{tag}");
        }
        assert!(release_url("v0.1.1-rc.1", true).is_ok());
        for tag in ["https://example.com", "v0.1.1/evil", "0.1.1"] {
            assert!(release_url(tag, true).is_err(), "{tag}");
        }
    }

    #[test]
    fn each_system_gets_its_file() {
        let v = Version::parse("0.10.7").unwrap();
        let name = |os, arch, portable, appimage| file_name(os, arch, portable, appimage, &v);
        assert_eq!(name("macos", "aarch64", false, false).unwrap(), "Type.X.Recomp_0.10.7_macOS_Apple_Silicon.dmg");
        assert_eq!(name("windows", "x86_64", false, false).unwrap(), "Type.X.Recomp_0.10.7_x64-setup.exe");
        assert_eq!(name("windows", "aarch64", true, false).unwrap(), "Type.X.Recomp_0.10.7_x64-portable.zip");
        assert_eq!(name("linux", "x86_64", false, true).unwrap(), "Type.X.Recomp_0.10.7_amd64.AppImage");
        assert_eq!(name("linux", "x86_64", false, false).unwrap(), "Type.X.Recomp_0.10.7_amd64.deb");
        assert_eq!(name("android", "aarch64", false, false).unwrap(), "typex2-android.apk");
        for (os, arch) in [("macos", "x86_64"), ("linux", "aarch64"), ("android", "x86_64"), ("freebsd", "x86_64")] {
            assert!(name(os, arch, false, false).is_none(), "{os} {arch}");
        }
    }

    #[test]
    fn downloads_only_when_the_release_has_the_file() {
        let with = |assets: &[&str]| {
            let names: Vec<_> = assets.iter().map(|n| serde_json::json!({"name": n})).collect();
            serde_json::to_vec(&serde_json::json!({"tag_name": "v0.10.7", "draft": false, "prerelease": false, "assets": names})).unwrap()
        };
        let download = |body: &[u8]| decode_latest(StatusCode::OK, body, "0.10.6", mac).unwrap().unwrap().download;
        assert!(download(&with(&["Type.X.Recomp_0.10.7_macOS_Apple_Silicon.dmg", "typex2-android.apk"])));
        assert!(!download(&with(&["Type.X.Recomp_0.10.7_aarch64.dmg"])));
        assert!(!download(&release("v0.10.7")));
        let none = |_: &Version| None;
        assert!(!decode_latest(StatusCode::OK, &with(&["Type.X.Recomp_0.10.7_macOS_Apple_Silicon.dmg"]), "0.10.6", none).unwrap().unwrap().download);
    }

    #[test]
    fn downloads_stay_on_the_release_files() {
        assert_eq!(
            download_url("v0.10.7", false, mac).unwrap(),
            format!("{DOWNLOAD}v0.10.7/Type.X.Recomp_0.10.7_macOS_Apple_Silicon.dmg")
        );
        for tag in ["https://example.com", "../../evil", "v0.10.7/evil", "v0.10.7?x=1", "v0.11.0-rc.1"] {
            assert!(download_url(tag, false, mac).is_err(), "{tag}");
        }
        assert!(download_url("v0.10.7", false, |_| None).is_err());
    }
}
