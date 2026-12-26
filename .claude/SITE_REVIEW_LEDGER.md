# Site branch ledger

What is left to do in the wiRedPanda website (`site` branch) and the web app it hosts, with the fix chosen for each.

- **State described:** `site` at `98f5cad05`, `master` and `wasm` at `2144602c2`, checked on 2026-12-26. Line numbers refer
  to those commits.
- **Done:** 25 of the 41 findings are fixed and live: 1-4, 6-10, 12, 13, 16, 18, 20-22, 24-26, 29, 30, 32-34 and 40. So are
  the new start page of the web app, the page components and the browser tests.
- **Finding numbers** are only identifiers. The order of work is in [Plan](#plan).

**Where fixes go:** site fixes go on `site`. App fixes, including the web app, go on `master`; `wasm` is then
fast-forwarded to `master`, which rebuilds the web app and commits it to `site`.

**Pushing to `site` deploys the live site.**

## Summary

| #   | Finding                                                | Priority | Fix goes on    | What is left                                      |
| --- | ------------------------------------------------------ | -------- | -------------- | ------------------------------------------------- |
| 31  | Web app: cancelled save looks saved, file name lost    | High     | `master`       | All: Design A                                     |
| 38  | Web app: a second file with the same name doesn't open | High     | `master`       | All: Design A                                     |
| 35  | Web app: "Yes" to save on close loses the circuit      | High     | `master`       | The tab closes by itself: Design A                |
| 36  | Web app: no warning before losing unsaved work         | High     | `master`       | Recovery, and recent files: Design A              |
| 37  | Web app: exports and imports use hidden storage        | High     | `master`       | Making them work: Design A                        |
| 41  | The README's main image is missing                     | Low      | `master`       | All                                               |
| 39  | Web app: large download                                | Low      | `master`       | A size limit in `wasm.yml`                        |
| 27  | Demo video and screenshots show version 4.2            | Low      | `site`         | Approve the new files, push `demo-recorder`       |
| 14  | Web app builds grow the repository                     | Low      | Both           | On hold: two branches ready, not pushed           |
| 23  | Translation errors                                     | Low      | `site`         | Native speakers decide on 55 suggestions          |
| 19  | API docs: links without a name in the sidebar          | Low      | Doxygen        | A fix in Doxygen itself                           |
| 11  | `robots.txt` has no effect                             | Low      | New repository | The repository, and Search Console                |
| 17  | Dead GIBIS link in the profile on GitHub               | Low      | GitHub         | An owner of the organization changes it           |
| 5   | Checks aren't required for pull requests to `site`     | Low      | GitHub         | The setting                                       |
| 15  | Dependencies held back                                 | Low      | `site`         | Waiting on upstream                               |
| 28  | Web app doesn't fit a phone screen                     | -        | -              | Not planned: phones aren't supported              |

## Plan

1. **The web app's files:** [Design A](#design-a-web-app-files), on `master`. The rewrite branches don't hold this back.
2. **The demo (27):** files now open whole, which it waited for. The owner still has to approve the recorded files.
3. **Small ones:** 41, 39, 11, 17 and 5.
4. **Web app builds (14):** on hold.

**Fixed choices**

- Language: a banner offers the visitor's language, and nothing redirects automatically.
- Analytics: both dashboards stay, and each receives every event.
- `.panda` files: custom images, sounds and linked waveforms stay outside the file until the rewrite of the main
  codebase is finished.
- The web app keeps the multi-threaded Qt build. It needs Qt Multimedia, which Qt 6.12.1 doesn't provide for
  single-threaded web builds.
- The fonts for Chinese, Japanese and Korean (9.3 MB of the download) are not loaded later.

## Design A: web app files

**Covers:** 31, 35, 36, 37, 38

**Root cause:** the app treats the browser's in-memory file system as if it were the user's disk. Qt's
`QFileDialog::saveFileContent()` can't replace it: in Qt 6.9.3 it returns nothing and ignores a cancelled or
failed save, so the app can't know whether the file was saved.

1. **New file interface.** `FileDialogProvider` returns a path that the caller reads or writes, but a browser has
   no paths and its file pickers are asynchronous. Replace it with two asynchronous operations, used by every
   caller on desktop and web:
   - `openFiles(filters, callback)` delivers documents (name, content and an opaque handle) or Cancelled.
   - `saveFile(name, filters, content, callback)` delivers Saved, Downloaded, Cancelled or Failed, with the name
     and handle.
   - The desktop version uses non-blocking `QFileDialog` and `QSaveFile`. The browser version uses
     `showOpenFilePicker()` and `showSaveFilePicker()`, or a file input and a download where those are missing.
     It reports Saved only when the browser's `close()` finishes.
   - Exporters write to a `QIODevice` instead of a file name. Tabs hold a document identity (a path on desktop,
     a handle in the browser) instead of a `QFileInfo`.
   - Copy the bytes out of the app's memory before writing, because the threaded build uses shared memory and
     browsers reject shared buffers here.
2. **Saving in three steps.** Split `WorkSpace::save()` into serialize, `saveFile()` and `markSaved()`. Only the
   last one clears the `*`, sets the file name and deletes the recovery copy. Closing a tab or quitting continues
   only after Saved. After Downloaded, the tab closes but the recovery copy stays.
3. **One code path.** Remove the `Q_OS_WASM` branches from `openFile()`, `saveFile()` and `saveFileAs()`. With a
   remembered handle, Save writes to the same file without asking again, as on desktop.
4. **Recovery store.** Keep unsaved work in IndexedDB, one record per tab: id, session, name, bytes, time and file
   handle. Each running copy of the app holds a Web Lock for its session, and only records of sessions whose lock
   is gone are offered for recovery. Don't use Emscripten's IDBFS: its sync makes the store match one browser
   tab's files, so two open tabs would delete each other's.
5. **Honest wording.** Firefox and Safari can't report whether a download was kept. Say "Downloaded" there instead
   of "Saved", and keep the recovery copy for 7 days.

**Tests:** unit tests with a stub for success, cancel, failure and equal names; then a browser test of the built
app that checks the bytes of the file that comes out.

## Web app and desktop app

### 31. Cancelled save looks saved, and the file name is lost

Edit a circuit, press Save and cancel the browser's dialog. The tab loses its unsaved marker (`*`), and is renamed
from `counter.panda` to `wiredpanda_save.panda`, which is also the name offered for the file.

- **Cause:** `saveFileAs()` (`App/UI/WorkspaceManager.cpp:460-476`) first saves to `/tmp/wiredpanda_save.panda`. That
  marks the tab as saved and renames it before the dialog opens.
- **Tabs get mixed up:** every saved tab points to that same hidden file. After saving two circuits, "Reload File" on
  the first closed it and left only the second, which was empty.

**Fix:** [Design A](#design-a-web-app-files), steps 1-3. Nothing changes until the browser reports a result, the name
comes from the browser's handle, and each tab has its own document identity.

### 38. A second file with the same name doesn't open

With `same.panda` open, opening a different file also called `same.panda` keeps showing the first one, without a
message. This affects a newer copy of a file, or `lab1.panda` from two folders.

- **Cause:** `openFile()` (`App/UI/WorkspaceManager.cpp:380-396`) stores the file under its bare name, and
  `loadPandaFile()` switches to the tab already using that name.

**Fix:** [Design A](#design-a-web-app-files), step 1: tabs are identified by document, not by name. Where the browser
provides handles, compare them with `isSameEntry()` and switch tabs only when it really is the same file. Add "(2)"
when two open tabs share a name.

### 35. "Yes" to save on close

**Live:** "Yes" hands the file to the browser and keeps the tab open, with a message to close it again once the file is
saved (`App/UI/WorkspaceManager.cpp:705-715`).

**Still to do:** [Design A](#design-a-web-app-files), steps 1 and 2, so that the tab can close by itself.

### 36. Losing unsaved work

**Live:** the browser asks before leaving with unsaved changes.

**Still to do:** the circuit can't be recovered afterwards. The lists of autosaved and recent files are in
`localStorage`, but the files themselves are in memory and vanish on reload (code reading).

- Autosave writes to the recovery store in [Design A](#design-a-web-app-files), step 4, half a second after each
  change, because a browser may stop work during unload. Phones often skip that event, so also save on
  `visibilitychange`. Offer the recovered circuits on the next start.
- Recent files: store the browser's file handles where supported and ask for permission on reopening. In other
  browsers, keep copies of the recent circuits in IndexedDB.

### 37. Exports and imports

**Live:** exports, waveform files, IC extraction and the image and sound pickers say that they aren't available in the
web version yet, and "Make file self-contained" names the files that stay separate.

**Still to do:** [Design A](#design-a-web-app-files) moves every open, save and export to the new interface, and each
reports success only on Saved or Downloaded. In the browser, an export must not call `QDesktopServices::openUrl()`, which
would point to a hidden file.

A circuit can also depend on files next to it, which a browser can't reach:

| Content                  | In the `.panda` file          | In the web app                                             |
| ------------------------ | ----------------------------- | ---------------------------------------------------------- |
| Embedded ICs             | In full, including nested ICs | Works                                                      |
| ICs from a file          | Name only                     | Embed when added; when opening a file, ask for missing ICs |
| Custom images and sounds | Name only                     | Hide the option                                            |
| Linked waveform          | Name only                     | Hide the option                                            |

### 39. Large download

`wiredpanda.wasm` is 53 MB, or 22.8 MB as transferred. The start page shows the progress and the size.

**Still to do:** a size limit in `wasm.yml`, so that growth is noticed.

### 41. The README's main image is missing

All three READMEs on `master` show `https://gibis-unifesp.github.io/wiRedPanda/demo.gif`, which returns 404.

**Fix:** add a current screenshot to `master` and use a relative path in all three READMEs. Check links in Markdown files in
`lint.yml`.

## Site

### 27. Demo video and screenshots show version 4.2

`npm run demo` opens a bundled example in the released web app and records the video and the screenshots, in light and
dark. It is on the local branch `demo-recorder`, not pushed. `site` still has the old video.

**Still to do:** the owner approves the recorded files, and then a workflow that runs it after each release and opens a pull
request with them, for a person to check.

### 23. Translation errors

The texts are JSON files in `src/i18n/texts/`, translated at
<https://hosted.weblate.org/projects/wiredpanda/website/>. Weblate opens pull requests against `site` from the branch
`weblate-translations-site`. The definite errors were corrected.

**Still to do:** 55 likely errors wait there as suggestions, for native speakers to accept or reject. All 38 translations
were compared with the English by Claude, and no native speaker has checked them. The review is least reliable for Bengali,
Estonian, Hebrew, Latvian, Lithuanian, Persian and Thai.

### 11. `robots.txt` has no effect

Crawlers only read it from the domain root, and `https://gibis-unifesp.github.io/robots.txt` returns 404.

**Fix:** create the `GIBIS-UNIFESP/gibis-unifesp.github.io` repository, which serves the domain root, with a `robots.txt`
that names this sitemap and a page that links to the project. Delete `public/robots.txt` here. Submit the sitemap in Search
Console.

### 17. Dead GIBIS link

The profile of the organization on GitHub links to `http://gibis.unifesp.br`, which doesn't answer. An owner should replace
it. The link in the site's footer is corrected, and a workflow on `master` checks the external links every week.

### 19. API docs: links without a name

The arrows in the sidebar's tree are links with no readable name. Doxygen's `navtree.js` creates them.

**Fix:** in Doxygen itself, with a report and a pull request. Then update the version used in CI.

## Repository, CI and dependencies

### 5. Checks aren't required

Pull requests to `site` run every check and the build, but they can be merged when one fails: the branch is protected
without required checks.

**Fix:** require them, in a way that still lets the two release workflows push.

### 14. Web app builds grow the repository

`wiredpanda.wasm` is about 53 MB, and the history of `site` contains 37 versions of it.

**On hold.** New builds as packages are ready on two local branches, not pushed: `ci/web-app-package` for `master`, and
`web-app-package` for `site`. In this order, because a build committed after the rewrite would bring the problem back:

1. Push the first, and update `wasm`. `wasm.yml` then pushes the build as a package to the GitHub Container Registry, and
   commits only a small file with its digest, size and version.
2. Check that the package can be downloaded. It starts private, which the site's deployment can read, but `npm run wasm`
   without a token can't. A repository administrator has to make it public once, in the package's settings, if the
   organization allows public packages.
3. Push the second. `site.yml` then downloads exactly that digest into `public/wasm/`, which becomes ignored.
4. Remove `public/wasm/` from the history of `site` with `git filter-repo` and force push. Before that, make a backup and
   pause the release workflows. Afterwards, everyone fetches the branch again.

### 15. Dependencies held back

Still so on 2026-12-26:

- **TypeScript is at 6.0.3,** and 7.1.2 is out. `@astrojs/check` 0.9.12 supports only 5 and 6, and `typescript-eslint` 8.77.0
  requires a version below 6.1.
- **`css-what` is at 7.0.0,** which causes 6 moderate `npm audit` advisories. `svgo` 4.1.0 requires it and doesn't accept
  the patched 8.1.0. Exposure is very low, since `svgo` would only process this repository's own SVGs at build time.

**Fix:** wait for updates of `svgo` and the TypeScript tools, which Dependabot will offer. `strict-peer-deps=true` keeps
TypeScript 7 out until then. Don't override `css-what`, and don't run `npm audit fix --force`, which would install
Astro 5.

## Not covered

- Real phones, real Safari and screen readers
- Performance beyond one quick load, and demo video playback in Safari
- The fix of "Try out" (16) on the live site: it was tested with 13 first visits to a local copy, in Chrome
- The generated WASM code, most of the web app's features, and the parts of the app's code that aren't specific to the
  browser
