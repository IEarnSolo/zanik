from __future__ import annotations

import hashlib
import json
import os
import shutil
import secrets
import subprocess
import sys
import tempfile
import time
import zipfile
from pathlib import Path, PurePosixPath

from .cache import BundleCache, CachedBundle
from .lifecycle import PterodactylProvider, safe_archive_name, sha256


CRITICAL_REMOTE_ASSETS = {
    "asset-manifest.json",
    "world-map.jpg",
    "world-map-1024.jpg",
    "world-map-2048.jpg",
    "buildings/catalog.json",
    "npc-catalog.json",
    "npc-identities.tsv",
    "quest-catalog.json",
    "quest-runtime-catalog.tsv",
    "quest-step-locations.json",
    "recipe-unlocks.json",
    "recipe-runtime-catalog.tsv",
    "resource-catalog.json",
    "resource-identities.tsv",
}
DELTA_ON_START_MARKER = b"ZANIK_ASSET_DELTA_ON_START=1"

GAME_EXECUTABLE = Path("RSDragonwilds/Binaries/Win64/RSDragonwilds-Win64-Shipping.exe")


def _tree_size(path: Path) -> int:
    try:
        return sum(item.stat().st_size for item in path.rglob("*") if item.is_file())
    except OSError:
        return 0


def compact_completed_asset_work(work_root: Path) -> int:
    """Drop reproducible output while preserving the expensive incremental exports."""
    marker = work_root / ".zanik-asset-work.json"
    journal = work_root / "extraction-journal.json"
    try:
        owner = json.loads(marker.read_text(encoding="utf-8-sig"))
        state = json.loads(journal.read_text(encoding="utf-8-sig"))
    except (OSError, UnicodeError, json.JSONDecodeError):
        return 0
    if owner.get("owner") != "Zanik asset extractor" or state.get("stage") != "complete":
        return 0
    pipeline = work_root / "pipeline"
    targets = [work_root / "generated-web.previous", pipeline / "web", pipeline / "internal"]
    targets.extend(pipeline.glob("*.log") if pipeline.is_dir() else ())
    reclaimed = 0
    for target in targets:
        try:
            if target.is_dir():
                reclaimed += _tree_size(target); shutil.rmtree(target)
            elif target.is_file():
                reclaimed += target.stat().st_size; target.unlink()
        except OSError:
            continue
    return reclaimed


def cleanup_extraction_output(output: Path) -> int:
    """Remove Manager-owned bundle copies and upload parts after cache insertion."""
    if not output.is_dir():
        return 0
    reclaimed = 0
    for target in output.iterdir():
        if target.is_file() and target.name.startswith("zanik-assets-") and target.suffix.lower() == ".zip":
            try:
                reclaimed += target.stat().st_size; target.unlink()
            except OSError:
                continue
        elif target.is_dir() and target.name.startswith("zanik-assets-") and target.name.endswith("-parts"):
            try:
                reclaimed += _tree_size(target); shutil.rmtree(target)
            except OSError:
                continue
    return reclaimed


def background_creation_flags(platform: str = os.name) -> int:
    """Hide console-only helpers when launched by the Windows GUI."""
    return int(getattr(subprocess, "CREATE_NO_WINDOW", 0)) if platform == "nt" else 0


def expected_asset_contract(tool_root: Path) -> dict:
    candidates = (tool_root / "asset-tools" / "extraction-recipes.json",
                  tool_root / "extraction-recipes.json")
    path = next((candidate for candidate in candidates if candidate.is_file()), None)
    if path is None:
        raise RuntimeError("The packaged extraction recipe is missing")
    value = json.loads(path.read_text(encoding="utf-8"))
    recipe = value.get("schemaVersion")
    profile = value.get("catalogProfile", {}).get("version")
    if not isinstance(recipe, int) or recipe < 1 or not isinstance(profile, str) or not profile:
        raise RuntimeError("The packaged extraction recipe contract is invalid")
    return {"extractionRecipeVersion": recipe, "compatibilityProfileVersion": profile,
            "extractionRecipeSha256": hashlib.sha256(path.read_bytes()).hexdigest(),
            "criticalFiles": sorted(CRITICAL_REMOTE_ASSETS - {"asset-manifest.json"})}


def asset_contract_presentation(status: dict | None, manager_version: str,
                                latest_release: dict | None = None,
                                current_contract: dict | None = None) -> dict[str, str]:
    """Explain active website-asset freshness independently from the server payload."""
    status = status or {}
    latest_release = latest_release or {}
    latest = latest_release.get("assetContract") or {}
    active = {
        "extractionRecipeVersion": status.get("extractionRecipeVersion"),
        "compatibilityProfileVersion": status.get("compatibilityProfileVersion"),
        "extractionRecipeSha256": status.get("extractionRecipeSha256"),
    }
    latest_known = (isinstance(latest.get("extractionRecipeVersion"), int)
                    and isinstance(latest.get("compatibilityProfileVersion"), str)
                    and isinstance(latest.get("extractionRecipeSha256"), str))
    keys = ("extractionRecipeVersion", "compatibilityProfileVersion", "extractionRecipeSha256")
    active_matches_latest = latest_known and all(active.get(key) == latest.get(key) for key in keys)
    latest_changes_assets = latest_known and (not current_contract or any(
        latest.get(key) != current_contract.get(key) for key in keys))
    if latest_release.get("updateAvailable") and latest_changes_assets and not active_matches_latest:
        version = str(latest_release.get("latestVersion") or "the latest version")
        return {
            "text": f"Website assets · Update Manager to {version}, then refresh assets",
            "state": "available",
            "tooltip": (f"Zanik Manager {version} contains changed website extraction rules or a newer reviewed "
                        "asset profile. Update Manager first, then use the incremental asset refresh; updating the "
                        "Zanik server payload is not required unless its separate status also reports an update."),
        }
    if latest_release.get("updateAvailable") and latest_changes_assets and active_matches_latest:
        version = str(latest_release.get("latestVersion") or "the latest version")
        return {"text": f"Website assets · Current for Manager {version}", "state": "current",
                "tooltip": ("The active bundle already matches the latest published asset contract. Update Manager "
                            "for the current tools; no additional extraction is required.")}
    if status.get("checking"):
        return {"text": "Website assets · Checking…", "state": "neutral",
                "tooltip": "Manager is checking the active bundle's extraction contract and critical files."}
    if status.get("valid"):
        return {"text": f"Website assets · Up to date with Manager {manager_version}", "state": "current",
                "tooltip": ("The active website bundle matches this Manager's extraction recipe and reviewed "
                            "compatibility profile. No asset extraction is required.")}
    if status.get("installed") is False:
        return {"text": "Website assets · Missing", "state": "available",
                "tooltip": "No readable active asset manifest was found. Extract and deploy a validated bundle."}
    return {"text": f"Website assets · Refresh available in Manager {manager_version}", "state": "available",
            "tooltip": ("The active website bundle does not match this Manager's extraction contract or failed a "
                        "critical validation check. Use Assets to perform an incremental refresh when possible.")}


def asset_setup_mode(use_cached: bool, resume_status: dict | None) -> str:
    """Choose the cheapest safe source for a guided asset setup."""
    if use_cached:
        return "cached"
    if resume_status and resume_status.get("incremental"):
        return "incremental"
    if resume_status:
        return "resume"
    return "new"


def resume_activity_message(stage: str) -> str:
    """Describe exactly which expensive work a verified resume will repeat."""
    if stage == "mappings":
        return ("Resuming from the verified mapping; Dragonwilds will not reopen. "
                "UnrealAssetScout will continue with catalog and artwork export.")
    return (f"Resuming verified asset work from stage {stage}; Dragonwilds and completed "
            "UnrealAssetScout exports will not run again.")


def game_root_id(path: Path) -> str:
    return hashlib.sha256(str(path.resolve()).lower().encode()).hexdigest()[:16]


def discover_steam_game_roots() -> list[Path]:
    candidates: list[Path] = []
    try:
        import winreg
        for hive in (winreg.HKEY_CURRENT_USER, winreg.HKEY_LOCAL_MACHINE):
            for key_name in (r"Software\Valve\Steam", r"Software\WOW6432Node\Valve\Steam"):
                try:
                    with winreg.OpenKey(hive, key_name) as key:
                        root = Path(winreg.QueryValueEx(key, "SteamPath")[0])
                        candidates.append(root / "steamapps" / "common" / "RSDragonwilds")
                except OSError:
                    pass
    except ImportError:
        pass
    for drive in "CDEFG":
        candidates.append(Path(f"{drive}:/SteamLibrary/steamapps/common/RSDragonwilds"))
    unique = []
    for path in candidates:
        if path.is_dir() and path not in unique:
            unique.append(path)
    return unique


def dragonwilds_is_running(runner=subprocess.run, platform: str = os.name) -> bool:
    """Return whether a Windows Dragonwilds client process is currently running."""
    if platform != "nt":
        return False
    result = runner(
        ["powershell.exe", "-NoProfile", "-NonInteractive", "-Command",
         "@(Get-Process -Name 'RSDragonwilds*' -ErrorAction SilentlyContinue).Count"],
        capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=15,
        creationflags=background_creation_flags(platform),
    )
    try:
        return int((result.stdout or "0").strip().splitlines()[-1]) > 0
    except (ValueError, IndexError):
        return False


def request_dragonwilds_close(runner=subprocess.run, timeout: int = 120,
                              platform: str = os.name) -> bool:
    """Request a normal window close and wait; never terminates the process."""
    if platform != "nt":
        return True
    runner(
        ["powershell.exe", "-NoProfile", "-NonInteractive", "-Command",
         "Get-Process -Name 'RSDragonwilds*' -ErrorAction SilentlyContinue | "
         "ForEach-Object { [void]$_.CloseMainWindow() }"],
        capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=15,
        creationflags=background_creation_flags(platform),
    )
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if not dragonwilds_is_running(runner, platform):
            return True
        time.sleep(1)
    return False


class AssetExtractor:
    def __init__(self, tool_root: Path, cache: BundleCache):
        self.tool_root = tool_root
        self.cache = cache

    def _python(self) -> str:
        embedded = self.tool_root / "runtime" / "python.exe"
        return str(embedded if embedded.is_file() else Path(sys.executable))

    def toolchain_summary(self, game_root: Path) -> str:
        version = "unknown"
        payload = self.tool_root.parent / "payload" / "server-payload.json"
        recipe_path = self.tool_root / "asset-tools" / "extraction-recipes.json"
        lock_path = self.tool_root / "asset-tools" / "tools.lock.json"
        try:
            version = str(json.loads(payload.read_text(encoding="utf-8")).get("version", version))
        except (OSError, UnicodeError, json.JSONDecodeError):
            pass
        try:
            recipe = str(json.loads(recipe_path.read_text(encoding="utf-8")).get("schemaVersion", "unknown"))
        except (OSError, UnicodeError, json.JSONDecodeError):
            recipe = "unknown"
        try:
            tools = json.loads(lock_path.read_text(encoding="utf-8")).get("tools", {})
            uas = str(tools.get("unreal-asset-scout-windows-x86_64", {}).get("version", "unknown"))
            python_version = str(tools.get("python-embed-windows-x86_64", {}).get("version", "unknown"))
            ue4ss = str(tools.get("ue4ss-windows-x86_64", {}).get("version", "unknown"))
        except (OSError, UnicodeError, json.JSONDecodeError):
            uas = python_version = ue4ss = "unknown"
        game_build = "unknown"
        tool = self.tool_root / "tools" / "zanik_assets.py"
        try:
            completed = subprocess.run(
                [self._python(), str(tool), "show-build", "--game-root", str(game_root)],
                capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=30,
                creationflags=background_creation_flags(),
            )
            if completed.returncode == 0 and completed.stdout.strip():
                game_build = completed.stdout.strip()
        except (OSError, subprocess.SubprocessError):
            pass
        return (f"Zanik Manager/extractor {version} · recipe {recipe} · game {game_build} · "
                f"UnrealAssetScout {uas} · UE4SS {ue4ss} · Python {python_version}")

    def mapping_preflight(self, game_root: Path, recovery_root: Path) -> dict:
        tool = self.tool_root / "tools" / "zanik_assets.py"
        completed = subprocess.run(
            [self._python(), str(tool), "mapping-status", "--game-root", str(game_root),
             "--recovery-root", str(recovery_root)], capture_output=True, text=True,
            encoding="utf-8", errors="replace", timeout=60,
            creationflags=background_creation_flags(),
        )
        if completed.returncode:
            raise RuntimeError("Asset preflight failed: " + (completed.stderr or completed.stdout).strip())
        return json.loads(completed.stdout)

    def validate_bundle(self, bundle: Path, contract: dict | None = None) -> None:
        try:
            with zipfile.ZipFile(bundle) as archive:
                _members, manifest, _raw = AssetDeployer._bundle_members(archive)
        except (OSError, KeyError, ValueError, zipfile.BadZipFile, json.JSONDecodeError) as error:
            raise RuntimeError("Cached asset bundle manifest is unreadable") from error
        if contract:
            if (manifest.get("extractionRecipeVersion") != contract.get("extractionRecipeVersion")
                    or manifest.get("compatibilityProfile", {}).get("version") !=
                    contract.get("compatibilityProfileVersion")
                    or manifest.get("extractionRecipeSha256") !=
                    contract.get("extractionRecipeSha256")):
                raise RuntimeError(
                    "The selected asset bundle uses an older extraction recipe or compatibility profile. "
                    "Update the retained incremental cache or perform a new extraction before uploading it.")

    @staticmethod
    def _file_sha256(path: Path) -> str:
        value = hashlib.sha256()
        with path.open("rb") as stream:
            for chunk in iter(lambda: stream.read(1024 * 1024), b""):
                value.update(chunk)
        return value.hexdigest()

    def current_fingerprints(self, game_root: Path) -> dict[str, str]:
        paths = {
            "gameExecutableSha256": game_root / GAME_EXECUTABLE,
            "recipeSha256": self.tool_root / "asset-tools" / "extraction-recipes.json",
            "toolLockSha256": self.tool_root / "asset-tools" / "tools.lock.json",
        }
        missing = [str(path) for path in paths.values() if not path.is_file()]
        if missing:
            raise RuntimeError("Cannot validate resumable extraction; required file is missing: " + ", ".join(missing))
        fingerprints = {name: self._file_sha256(path) for name, path in paths.items()}
        fingerprints["gameContentSha256"] = self._game_content_inventory_sha256(game_root)
        return fingerprints

    @staticmethod
    def _game_content_inventory_sha256(game_root: Path) -> str:
        roots = (game_root / "RSDragonwilds/Content/Paks", game_root / "Content/Paks")
        files = sorted({path for root in roots if root.is_dir() for path in root.iterdir()
                        if path.is_file() and path.suffix.casefold() in {".pak", ".ucas", ".utoc"}},
                       key=lambda path: (path.name.casefold(), path.name))
        if not files:
            raise RuntimeError("Cannot validate resumable extraction; Dragonwilds content containers are missing")
        value = hashlib.sha256()
        for path in files:
            value.update(f"{path.name}\t{path.stat().st_size}\n".encode("utf-8"))
        return value.hexdigest()

    @staticmethod
    def _manifest_content_inventory_sha256(records: object) -> str:
        if not isinstance(records, list) or not records:
            return ""
        normalized = []
        for record in records:
            if not isinstance(record, dict) or not isinstance(record.get("name"), str) \
                    or not isinstance(record.get("size"), int):
                return ""
            normalized.append((record["name"], record["size"]))
        value = hashlib.sha256()
        for name, size in sorted(normalized, key=lambda item: (item[0].casefold(), item[0])):
            value.update(f"{name}\t{size}\n".encode("utf-8"))
        return value.hexdigest()

    def resume_compatibility(self, work_root: Path, game_root: Path) -> dict | None:
        status = self.resumable(work_root)
        if not status:
            return None
        current = self.current_fingerprints(game_root)
        expected = status.get("fingerprints", {})
        required = {"gameExecutableSha256", "recipeSha256", "toolLockSha256"}
        missing_required = sorted(required - set(expected))
        mismatches = missing_required + [
            name for name, value in current.items()
            if name in expected and expected.get(name) != value
        ]
        incremental = status.get("stage") == "complete"
        unsafe = [name for name in mismatches if name == "toolLockSha256"]
        return {**status, "compatible": not (unsafe if incremental else mismatches),
                "incremental": incremental, "mappingRequired": "gameExecutableSha256" in mismatches,
                "mismatches": mismatches, "unsafeMismatches": unsafe}

    def bundle_compatible_with_game(self, bundle: Path, game_root: Path,
                                    executable_sha256: str | None = None,
                                    contract: dict | None = None) -> bool:
        try:
            with zipfile.ZipFile(bundle) as archive:
                manifest = json.loads(archive.read("asset-manifest.json"))
            source = manifest.get("sourceExecutable") or {}
            fingerprints = self.current_fingerprints(game_root)
            current = executable_sha256 or fingerprints["gameExecutableSha256"]
            if (source.get("sha256") != current
                    or self._manifest_content_inventory_sha256(manifest.get("sourceContainers"))
                    != fingerprints["gameContentSha256"]):
                return False
            if contract and (manifest.get("extractionRecipeVersion") != contract.get("extractionRecipeVersion")
                             or manifest.get("compatibilityProfile", {}).get("version") !=
                             contract.get("compatibilityProfileVersion")
                             or manifest.get("extractionRecipeSha256") !=
                             contract.get("extractionRecipeSha256")):
                return False
            return True
        except (OSError, KeyError, ValueError, zipfile.BadZipFile, json.JSONDecodeError, RuntimeError):
            return False

    def compatible_cached_bundles(self, game_root: Path, contract: dict) -> list[CachedBundle]:
        """Return validated cache entries that already satisfy the current extraction contract."""
        items = self.cache.list(game_root_id(game_root))
        if not items:
            return []
        fingerprints = self.current_fingerprints(game_root)
        executable_sha256 = fingerprints["gameExecutableSha256"]
        return [item for item in items
                if self.bundle_compatible_with_game(item.path, game_root,
                                                    executable_sha256, contract)]

    def incremental_baseline_bundle(self, game_root: Path, work_root: Path) -> Path | None:
        """Find the validated bundle produced from the retained workspace's current inputs."""
        try:
            state = json.loads((work_root / "pipeline" / "incremental-state.json").read_text(
                encoding="utf-8-sig"))
            fingerprints = state.get("fingerprints", {})
            recipe_sha = state.get("recipeSha256") or fingerprints.get("recipeSha256")
            executable_sha = fingerprints.get("gameExecutableSha256")
            content_sha = fingerprints.get("gameContentSha256")
            for item in self.cache.list(game_root_id(game_root)):
                with zipfile.ZipFile(item.path) as archive:
                    manifest = json.loads(archive.read("asset-manifest.json"))
                source = manifest.get("sourceExecutable") or {}
                if (manifest.get("schemaVersion") == 2 and manifest.get("compatibility") == "compatible"
                        and manifest.get("extractionStage") == "validated-and-packaged"
                        and manifest.get("extractionRecipeSha256") == recipe_sha
                        and source.get("sha256") == executable_sha
                        and self._manifest_content_inventory_sha256(manifest.get("sourceContainers")) == content_sha):
                    return item.path
        except (OSError, KeyError, ValueError, zipfile.BadZipFile, json.JSONDecodeError):
            return None
        return None

    def extraction_requires_mapping(self, game_root: Path, work_root: Path | None,
                                    usmap: Path | None = None, resume: bool = False,
                                    incremental: bool = False) -> bool:
        """Fail closed unless a verified retained mapping covers this extraction."""
        if usmap:
            return False
        if not resume and not incremental:
            return True
        if work_root is None:
            return True
        status = self.resume_compatibility(work_root, game_root)
        if not status or not status.get("compatible"):
            return True
        if incremental:
            return bool(status.get("mappingRequired"))
        return status.get("stage") == "created"

    def extract(self, game_root: Path, output: Path, event=lambda event: None,
                usmap: Path | None = None, keep_work: bool = False,
                preserve_existing_loader: bool = False,
                recovery_root: Path | None = None, work_root: Path | None = None,
                resume: bool = False, incremental: bool = False) -> CachedBundle:
        script = self.tool_root / "init-assets.ps1"
        if not script.exists():
            raise FileNotFoundError("The bundled Windows asset extractor is missing")
        mapping_required = self.extraction_requires_mapping(
            game_root, work_root, usmap=usmap, resume=resume, incremental=incremental)
        if mapping_required and dragonwilds_is_running():
            raise RuntimeError(
                "Dragonwilds is already running. Close the game before extraction, then try again. "
                "Zanik Manager will launch and close it automatically while generating mappings."
            )
        command = ["powershell.exe", "-NoProfile", "-NonInteractive", "-ExecutionPolicy", "Bypass", "-File",
                   str(script), "-GameRoot", str(game_root), "-OutputDirectory", str(output)]
        if usmap:
            command += ["-UsmapPath", str(usmap), "-SkipGameLaunch"]
        if keep_work:
            command.append("-KeepWork")
        if preserve_existing_loader:
            command.append("-PreserveExistingLoader")
        if recovery_root:
            command += ["-RecoveryDirectory", str(recovery_root)]
        if work_root:
            command += ["-WorkDirectory", str(work_root)]
        if resume:
            command.append("-Resume")
        if incremental:
            command.append("-Incremental")
            if work_root:
                baseline = self.incremental_baseline_bundle(game_root, work_root)
                if baseline:
                    command += ["-BaselineBundle", str(baseline)]
        # Manager uploads directly from the validated full bundle and creates a
        # tiny semantic delta itself. Standalone multipart output is redundant.
        command += ["-SkipBundleSet", "-SkipPostBuildValidation"]
        event({"phase": "extract", "message": self.toolchain_summary(game_root)})
        event({"phase": "extract", "message": "Starting the Windows client asset extractor"})
        process = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
                                   encoding="utf-8", errors="replace",
                                   creationflags=background_creation_flags())
        assert process.stdout
        for line in process.stdout:
            line = line.rstrip()
            if line.startswith("ZANIK_EVENT "):
                try:
                    event(json.loads(line[12:]))
                    continue
                except json.JSONDecodeError:
                    pass
            event({"phase": "extract", "message": line})
        code = process.wait()
        if code:
            raise RuntimeError(f"Asset extractor failed with exit code {code}")
        bundles = sorted(output.glob("zanik-assets-*.zip"), key=lambda path: path.stat().st_mtime, reverse=True)
        bundles = [path for path in bundles if "-parts" not in path.name]
        if not bundles:
            raise RuntimeError("Asset extraction completed without producing a bundle")
        with zipfile.ZipFile(bundles[0]) as archive:
            manifest = json.loads(archive.read("asset-manifest.json"))
        item = self.cache.add(bundles[0], game_root_id(game_root), manifest, move=True)
        reclaimed = cleanup_extraction_output(output)
        if work_root:
            reclaimed += compact_completed_asset_work(work_root)
        if reclaimed:
            event({"phase": "cleanup", "message":
                   f"Cleaned {reclaimed / (1024 ** 3):.2f} GiB of reproducible extraction output; the incremental cache was retained"})
        return item

    def resumable(self, work_root: Path) -> dict | None:
        journal = work_root / "extraction-journal.json"
        marker = work_root / ".zanik-asset-work.json"
        if not journal.is_file() or not marker.is_file():
            return None
        try:
            ownership = json.loads(marker.read_text(encoding="utf-8-sig"))
            value = json.loads(journal.read_text(encoding="utf-8-sig"))
        except (OSError, UnicodeError, json.JSONDecodeError):
            return None
        if ownership.get("owner") != "Zanik asset extractor" or value.get("schemaVersion") != 1:
            return None
        fingerprints = value.get("fingerprints", {})
        return {"stage": str(value.get("stage", "unknown")), "updatedAt": str(value.get("updatedAt", "")),
                "fingerprints": fingerprints if isinstance(fingerprints, dict) else {}}

    def discard(self, work_root: Path) -> None:
        tool = self.tool_root / "tools" / "zanik_assets.py"
        pending = work_root.parent / f"pending-cleanup-{work_root.name}.json"
        completed = subprocess.run(
            [self._python(), str(tool), "cleanup-work", "--work-root", str(work_root),
             "--pending-journal", str(pending)],
            capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=180,
        )
        if completed.returncode:
            raise RuntimeError("Could not safely discard the extraction workspace: " +
                               (completed.stderr or completed.stdout).strip())

class AssetDeployer:
    def __init__(self, provider: PterodactylProvider):
        self.provider = provider

    def activate(self, profile_id: str, server_id: str, server_root: str, bundle: Path,
                 progress=lambda current, total, path: None,
                 status=lambda message: None) -> dict:
        self.provider.preflight(server_id, "assets")
        root = server_root.rstrip("/")
        with tempfile.TemporaryDirectory(prefix="zanik-manager-assets-") as temporary:
            tree = Path(temporary) / "tree"
            with zipfile.ZipFile(bundle) as archive:
                members, manifest, target_manifest_raw = self._bundle_members(archive)
                expected = self._manifest_records(manifest)
                if expected is None:
                    raise RuntimeError("The selected asset bundle has an invalid file manifest")
                target_manifest_sha = sha256(target_manifest_raw)
                remote_manifest_path = f"{root}/zanik/assets/current/asset-manifest.json"
                try:
                    base_manifest_raw = self.provider.client.read_file(server_id, remote_manifest_path)
                    base_manifest = json.loads(base_manifest_raw)
                except Exception:
                    base_manifest_raw = b""
                    base_manifest = None
                if base_manifest_raw and sha256(base_manifest_raw) == target_manifest_sha:
                    status("Website assets already match this bundle; no upload or restart is needed")
                    return {"operationId": None, "manifest": manifest,
                            "bundleSha256": self._file_sha256(bundle), "fileCount": len(expected),
                            "archiveUpload": False, "deltaUpload": False, "unchanged": True,
                            "uploadedFileCount": 0, "restartRequested": False,
                            "restartPreviousUptime": None}
                semantic_plan = self._delta_plan(base_manifest, manifest) if self._manifest_delta_eligible(base_manifest) else None
                if semantic_plan == ([], []) and self._manifest_contract(base_manifest) == self._manifest_contract(manifest):
                    status("Website asset contents and extraction contract are unchanged; no upload or restart is needed")
                    return {"operationId": None, "manifest": base_manifest,
                            "bundleSha256": self._file_sha256(bundle), "fileCount": len(expected),
                            "archiveUpload": False, "deltaUpload": False, "unchanged": True,
                            "uploadedFileCount": 0, "restartRequested": False,
                            "restartPreviousUptime": None}
                helper = f"{root}/zanik/scripts/apply-asset-delta.sh"
                launcher = f"{root}/zanik/bin/zanik-server"
                running = self.provider.client.resources(server_id).get("current_state", "") == "running"
                if semantic_plan is not None and running:
                    if not self.provider._exists(server_id, helper):
                        raise RuntimeError(
                            "The target server's installed Zanik payload is missing the asset-delta helper. "
                            "Use Servers > Update / repair Zanik with this Manager, then retry; "
                            "the full bundle was not uploaded.")
                    try:
                        launcher_data = self.provider.client.read_file(server_id, launcher)
                    except Exception as error:
                        raise RuntimeError(
                            "The installed Zanik launcher could not be verified for delta activation. "
                            "Use Servers > Update / repair Zanik with this Manager, then retry; "
                            "the full bundle was not uploaded.") from error
                    if DELTA_ON_START_MARKER not in launcher_data:
                        raise RuntimeError(
                            "The installed Zanik launcher is from an older payload and does not support "
                            "delta-on-start activation. Use Servers > Update / repair Zanik with this "
                            "Manager, then retry; the full bundle was not uploaded.")
                    delta_result = self._activate_delta(
                        profile_id, server_id, root, archive, members, manifest, base_manifest_raw, base_manifest,
                        target_manifest_raw, bundle, Path(temporary), progress, status)
                    if delta_result is not None:
                        return delta_result
                    raise RuntimeError("The validated asset manifests could not produce a safe delta plan")
                # The full fallback is uncommon. Materialize and verify the
                # complete archive only when the server cannot apply a delta.
                tree.mkdir()
                for name, item in members.items():
                    target = tree / name
                    target.parent.mkdir(parents=True, exist_ok=True)
                    target.write_bytes(archive.read(item))
                for name, record in expected.items():
                    target = tree / name
                    if not target.is_file() or sha256(target.read_bytes()) != record["sha256"]:
                        raise RuntimeError(f"Bundle validation failed for {name}")
            journal = self.provider.journals
            from .journal import OperationJournal
            operation = OperationJournal.create(profile_id, "activate-assets")
            journal.save(operation)
            stage = f"{root}/.zanik-manager/staging/{operation.operation_id}/assets"
            self.provider._mkdir(server_id, stage)
            files = sorted(path for path in tree.rglob("*") if path.is_file())
            used_archives = False
            try:
                parts, index_data = self._make_parts(bundle, Path(temporary) / "parts")
                self.provider.client.write_file(server_id, f"{stage}/bundle-index.json", json.dumps(index_data, sort_keys=True).encode())
                for part in parts:
                    self.provider.client.upload(server_id, stage, part.name, part.read_bytes())
                    remote_hash = sha256(self.provider.client.download_file(server_id, f"{stage}/{part.name}"))
                    if remote_hash != sha256(part.read_bytes()):
                        raise RuntimeError(f"Remote part verification failed for {part.name}")
                    self.provider.client.decompress(server_id, stage, part.name)
                    self.provider.client.delete(server_id, stage, [part.name])
                self.provider.client.delete(server_id, stage, ["bundle-index.json"])
                representatives = set(CRITICAL_REMOTE_ASSETS)
                for record in index_data["parts"]:
                    names = record.get("files", [])
                    if names:
                        representatives.update((names[0], names[len(names) // 2], names[-1]))
                self._verify_remote_subset(server_id, stage, tree, representatives, progress)
                used_archives = True
            except Exception:
                # Some Pterodactyl versions acknowledge archive extraction without
                # doing it. Recreate the stage and use the slower verified path.
                operation.completed_steps.append("archive-upload-fallback")
                self.provider.client.delete(server_id, str(PurePosixPath(stage).parent), [PurePosixPath(stage).name])
                self.provider._mkdir(server_id, stage)
                for index, path in enumerate(files, 1):
                    relative = path.relative_to(tree).as_posix()
                    directory = str(PurePosixPath(stage) / PurePosixPath(relative).parent)
                    self.provider._mkdir(server_id, directory)
                    data = path.read_bytes()
                    self.provider.client.upload(server_id, directory, path.name, data)
                    progress(index, len(files), relative)
                self._verify_remote_subset(server_id, stage, tree, CRITICAL_REMOTE_ASSETS, progress)
            current = f"{root}/zanik/assets/current"
            previous = f"{root}/zanik/assets/previous"
            if self.provider._directory_exists(server_id, previous):
                self.provider.client.delete(server_id, f"{root}/zanik/assets", ["previous"])
            if self.provider._directory_exists(server_id, current):
                self.provider.client.rename(server_id, f"{root}/zanik/assets", [("current", "previous")])
                operation.rollback.append({"from": previous, "to": current})
            self.provider.client.rename(server_id, root, [(str(PurePosixPath(stage).relative_to(root)), "zanik/assets/current")])
            operation.state = "complete"; operation.completed_steps.append("assets-activated"); journal.save(operation)
            try:
                self.provider.client.delete(server_id, f"{root}/.zanik-manager/staging", [operation.operation_id])
            except Exception:
                pass
            journal.prune()
            restart_context = self._restart_runtime_if_running(server_id, status)
            restarted = restart_context is not None
            if restarted:
                operation.completed_steps.append("runtime-restart-requested"); journal.save(operation)
            return {"operationId": operation.operation_id, "manifest": manifest,
                    "bundleSha256": self._file_sha256(bundle), "fileCount": len(expected),
                    "archiveUpload": used_archives, "restartRequested": restarted,
                    "restartPreviousUptime": (restart_context or {}).get("previousUptime")}

    @staticmethod
    def _file_sha256(path: Path) -> str:
        value = hashlib.sha256()
        with path.open("rb") as stream:
            for block in iter(lambda: stream.read(1024 * 1024), b""):
                value.update(block)
        return value.hexdigest()

    @classmethod
    def _bundle_members(cls, archive: zipfile.ZipFile) -> tuple[dict[str, zipfile.ZipInfo], dict, bytes]:
        members: dict[str, zipfile.ZipInfo] = {}
        for item in archive.infolist():
            if item.is_dir():
                continue
            name = safe_archive_name(item.filename)
            if name in members or ((item.external_attr >> 16) & 0o170000) == 0o120000:
                raise RuntimeError(f"The selected asset bundle has an unsafe or duplicate entry: {name}")
            members[name] = item
        manifest_item = members.get("asset-manifest.json")
        if manifest_item is None:
            raise RuntimeError("The selected asset bundle has no asset manifest")
        target_manifest_raw = archive.read(manifest_item)
        try:
            manifest = json.loads(target_manifest_raw)
        except (UnicodeError, json.JSONDecodeError) as error:
            raise RuntimeError("The selected asset bundle manifest is unreadable") from error
        if manifest.get("compatible") is False or not cls._manifest_delta_eligible(manifest):
            raise RuntimeError("The selected asset bundle is marked incompatible")
        records = cls._manifest_records(manifest)
        if records is None or set(records) != set(members) - {"asset-manifest.json"}:
            raise RuntimeError("The selected asset bundle file set does not match its manifest")
        for name, record in records.items():
            size = record.get("size")
            if not isinstance(size, int) or size < 0 or members[name].file_size != size:
                raise RuntimeError(f"The selected asset bundle has an invalid size for {name}")
        return members, manifest, target_manifest_raw

    @staticmethod
    def _manifest_records(manifest: dict) -> dict[str, dict] | None:
        records = manifest.get("files")
        if not isinstance(records, list) or not records:
            return None
        result: dict[str, dict] = {}
        for record in records:
            if not isinstance(record, dict) or not isinstance(record.get("path"), str) \
                    or not isinstance(record.get("sha256"), str) or len(record["sha256"]) != 64:
                return None
            try:
                relative = safe_archive_name(record["path"])
            except ValueError:
                return None
            if relative in result:
                return None
            result[relative] = record
        return result

    @staticmethod
    def _manifest_contract(manifest: dict) -> dict:
        profile = manifest.get("compatibilityProfile") if isinstance(manifest, dict) else {}
        return {"schemaVersion": manifest.get("schemaVersion"),
                "extractionRecipeVersion": manifest.get("extractionRecipeVersion"),
                "extractionRecipeSha256": manifest.get("extractionRecipeSha256"),
                "compatibility": manifest.get("compatibility"),
                "compatibilityProfileVersion": profile.get("version") if isinstance(profile, dict) else None,
                "missingRequired": manifest.get("missingRequired")}

    @staticmethod
    def _manifest_delta_eligible(manifest: dict | None) -> bool:
        return bool(isinstance(manifest, dict)
                    and manifest.get("schemaVersion") == 2
                    and manifest.get("compatibility") == "compatible"
                    and not manifest.get("missingRequired")
                    and manifest.get("extractionStage") == "validated-and-packaged")

    @classmethod
    def _delta_plan(cls, base_manifest: dict, target_manifest: dict) -> tuple[list[dict], list[str]] | None:
        base_records = cls._manifest_records(base_manifest)
        target_records = cls._manifest_records(target_manifest)
        if base_records is None or target_records is None:
            return None
        changed = [target_records[path] for path in sorted(target_records)
                   if path not in base_records or base_records[path].get("sha256") != target_records[path].get("sha256")]
        return changed, sorted(set(base_records) - set(target_records))

    def _activate_delta(self, profile_id: str, server_id: str, root: str,
                        archive: zipfile.ZipFile, members: dict[str, zipfile.ZipInfo],
                        manifest: dict, base_manifest_raw: bytes, base_manifest: dict,
                        target_manifest_raw: bytes, bundle: Path, temporary: Path,
                        progress, status) -> dict | None:
        plan = self._delta_plan(base_manifest, manifest)
        target_records = self._manifest_records(manifest)
        if plan is None or target_records is None:
            return None
        changed, removed = plan
        if not changed and not removed:
            # A metadata-only manifest change still needs activation, but no game-derived file upload.
            status("Only asset manifest metadata changed; uploading the small delta")
        else:
            status(f"Uploading {len(changed)} changed asset file(s); {len(removed)} retired file(s) will be removed")
        request_id = secrets.token_hex(12)
        delta_root = temporary / "delta"
        files_root = delta_root / "files"
        files_root.mkdir(parents=True)
        spec = {"schemaVersion": 1, "requestId": request_id,
                "baseManifestSha256": sha256(base_manifest_raw),
                "targetManifestSha256": sha256(target_manifest_raw),
                "changed": [{"path": record["path"], "sha256": record["sha256"],
                             "size": record.get("size")} for record in changed],
                "removed": removed}
        (delta_root / "asset-delta.json").write_text(json.dumps(spec, sort_keys=True), encoding="utf-8")
        (delta_root / "target-asset-manifest.json").write_bytes(target_manifest_raw)
        checksum_lines = [f"{record['sha256']}  {record['path']}" for record in manifest["files"]]
        checksum_lines.append(f"{sha256(target_manifest_raw)}  asset-manifest.json")
        (delta_root / "target-files.sha256").write_bytes(
            ("\n".join(sorted(checksum_lines, key=str.casefold)) + "\n").encode("utf-8"))
        (delta_root / "target-files.list").write_bytes(
            ("\n".join(sorted([record["path"] for record in manifest["files"]]
                                + ["asset-manifest.json"])) + "\n").encode("utf-8"))
        (delta_root / "removed.list").write_bytes(
            ("\n".join(removed) + ("\n" if removed else "")).encode("utf-8"))
        (delta_root / "base-manifest.sha256").write_bytes(
            (sha256(base_manifest_raw) + "\n").encode("ascii"))
        for record in changed:
            relative = safe_archive_name(record["path"])
            item = members.get(relative)
            if item is None:
                raise RuntimeError(f"Changed asset is missing from the bundle: {relative}")
            data = archive.read(item)
            if len(data) != record.get("size") or sha256(data) != record["sha256"]:
                raise RuntimeError(f"Changed asset failed bundle verification: {relative}")
            target = files_root / relative
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(data)
        delta_zip = temporary / "asset-delta.zip"
        with zipfile.ZipFile(delta_zip, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=9) as archive:
            for path in sorted(delta_root.rglob("*")):
                if path.is_file():
                    archive.write(path, path.relative_to(delta_root).as_posix())
        stage = f"{root}/.zanik-manager/staging/asset-delta-{request_id}"
        self.provider._mkdir(server_id, stage)
        parts, _index = self._make_parts(delta_zip, temporary / "delta-parts")
        for index, part in enumerate(parts, 1):
            self.provider.client.upload(server_id, stage, part.name, part.read_bytes())
            if sha256(self.provider.client.download_file(server_id, f"{stage}/{part.name}")) != sha256(part.read_bytes()):
                raise RuntimeError(f"Remote delta part verification failed for {part.name}")
            self.provider.client.decompress(server_id, stage, part.name)
            self.provider.client.delete(server_id, stage, [part.name])
            progress(index, len(parts), part.name)
        report_path = f"{root}/zanik/state/asset-delta-status-{request_id}.json"
        pending_path = f"{root}/zanik/state/pending-asset-delta"
        self.provider.client.write_file(server_id, pending_path, (request_id + "\n").encode())
        resources = self.provider.client.resources(server_id)
        previous_uptime = int(resources.get("resources", {}).get("uptime") or 0)
        status("Stopping the game server before atomically activating the asset delta")
        self.provider.client.power(server_id, "stop")
        self.provider._wait_offline(server_id)
        status("Starting the game server and applying the staged asset delta")
        self.provider.client.power(server_id, "start")
        deadline = time.monotonic() + 180
        report = None
        while time.monotonic() < deadline:
            try:
                value = json.loads(self.provider._read_file_once(server_id, report_path))
                if value.get("requestId") == request_id:
                    report = value
                    break
            except Exception:
                pass
            time.sleep(2)
        if report is None:
            # Resolve the only ambiguous state with one manifest read, never a per-file scan.
            try:
                active = self.provider.client.read_file(server_id, f"{root}/zanik/assets/current/asset-manifest.json")
            except Exception as error:
                raise RuntimeError("Delta activation timed out and its final state could not be verified") from error
            if sha256(active) != sha256(target_manifest_raw):
                if sha256(active) == sha256(base_manifest_raw):
                    try:
                        self.provider.client.delete(server_id, f"{root}/.zanik-manager/staging",
                                                    [PurePosixPath(stage).name])
                    except Exception:
                        pass
                    raise RuntimeError("The restarted launcher did not apply the staged asset delta")
                raise RuntimeError("Delta activation timed out after the active bundle changed unexpectedly")
            report = {"status": "activated", "changed": len(changed), "removed": len(removed),
                      "fileCount": len(target_records)}
        if report.get("status") == "base-mismatch":
            raise RuntimeError("The active asset bundle changed during upload; reload it and retry safely")
        if report.get("status") != "activated":
            if report.get("status") == "busy":
                raise RuntimeError("Another server-side asset activation is already running; wait and retry")
            try:
                active = self.provider.client.read_file(server_id, f"{root}/zanik/assets/current/asset-manifest.json")
            except Exception as error:
                raise RuntimeError("Server-side delta validation failed and the active bundle could not be verified") from error
            if sha256(active) == sha256(base_manifest_raw):
                try:
                    self.provider.client.delete(server_id, f"{root}/.zanik-manager/staging",
                                                [PurePosixPath(stage).name])
                except Exception:
                    pass
                reason = str(report.get("reason") or "unknown")
                raise RuntimeError(
                    f"The restarted launcher rejected the staged asset delta ({reason})")
            raise RuntimeError("Server-side delta validation failed after the active bundle changed unexpectedly")
        try:
            self.provider.client.delete(server_id, f"{root}/zanik/state", [PurePosixPath(report_path).name])
            self.provider.client.delete(server_id, f"{root}/.zanik-manager/staging", [PurePosixPath(stage).name])
        except Exception:
            pass
        return {"operationId": request_id, "manifest": manifest,
                "bundleSha256": self._file_sha256(bundle), "fileCount": len(target_records),
                "archiveUpload": True, "deltaUpload": True, "unchanged": False,
                "uploadedFileCount": len(changed), "removedFileCount": len(removed),
                "restartRequested": True,
                "restartPreviousUptime": previous_uptime}

    def _restart_runtime_if_running(self, server_id: str, status=lambda message: None) -> dict | None:
        resources = self.provider.client.resources(server_id)
        if resources.get("current_state", "") != "running":
            return None
        previous_uptime = int(resources.get("resources", {}).get("uptime") or 0)
        status("Restarting the game server to load the new runtime catalogs")
        self.provider.client.power(server_id, "restart")
        return {"previousUptime": previous_uptime}

    @staticmethod
    def _make_parts(bundle: Path, output: Path, limit: int = 90 * 1024 * 1024) -> tuple[list[Path], dict]:
        output.mkdir(parents=True, exist_ok=True)
        with zipfile.ZipFile(bundle) as source:
            members = [item for item in source.infolist() if not item.is_dir()]
            groups=[]; current=[]; estimated=0
            for item in members:
                if item.compress_size > limit:
                    raise RuntimeError(f"A single asset exceeds the upload part limit: {item.filename}")
                safety=min(1024 * 1024, max(64, limit // 20))
                if current and estimated + item.compress_size > limit - safety:
                    groups.append(current); current=[]; estimated=0
                current.append(item); estimated += item.compress_size
            if current: groups.append(current)
            records=[]; parts=[]; queue=list(groups)
            while queue:
                group=queue.pop(0); candidate=output/"candidate.zip"
                with zipfile.ZipFile(candidate, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=9) as target:
                    for item in group: target.writestr(item, source.read(item))
                if candidate.stat().st_size >= limit and len(group)>1:
                    candidate.unlink(); middle=len(group)//2; queue[0:0]=[group[:middle],group[middle:]]; continue
                if candidate.stat().st_size >= limit:
                    candidate.unlink(); raise RuntimeError(f"A single generated asset part exceeds the upload limit: {group[0].filename}")
                part=output/f"assets-{len(parts)+1:03d}.zip"; candidate.replace(part)
                parts.append(part); records.append({"name":part.name,"sha256":sha256(part.read_bytes()),
                                                    "size":part.stat().st_size,"files":[safe_archive_name(item.filename) for item in group]})
        return parts, {"schemaVersion":1,"bundle":bundle.name,"bundleSha256":sha256(bundle.read_bytes()),"parts":records}

    def _verify_remote_subset(self, server_id: str, stage: str, tree: Path,
                              selected: set[str], progress) -> None:
        files = sorted(
            tree / safe_archive_name(relative)
            for relative in selected
            if (tree / safe_archive_name(relative)).is_file()
        )
        for index, path in enumerate(files, 1):
            relative = path.relative_to(tree).as_posix()
            actual=sha256(self.provider.client.download_file(server_id, str(PurePosixPath(stage)/relative)))
            if actual != sha256(path.read_bytes()):
                raise RuntimeError(f"Remote asset verification failed for {relative}")
            progress(index, len(files), relative)
