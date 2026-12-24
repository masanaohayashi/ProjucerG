# Fork Changes

This fork extends Projucer's GUI editor with practical support for several JUCE
components and workflows that are limited or missing in the original Projucer.

## JUCE 9.0.5

- Updated the pinned JUCE dependency and Projucer application version to 9.0.5.
- Integrated upstream alert API, VST3 category migration, and Android, Visual
  Studio, and Xcode exporter updates.

## JUCE 9.0.4

- Updated the pinned JUCE dependency and Projucer application version to 9.0.4.
- Integrated upstream Windows MIDI NuGet updates, Linux OpenGL ES package
  selection, and explicit fallthrough annotations.
- Regenerated application project files for the additional WebP
  and Opus compilation units.

## JUCE 9.0.2

- Updated the JUCE dependency and Projucer application version to 9.0.2.
- Integrated upstream Projucer fixes since 9.0.0: per-target Xcode framework
  build files, dSYM strip inputs, WebView interop version definitions, and
  Android Gradle/billing dependency updates.
- Updated the AI self-check to use the active JUCE checkout and compile the
  separate zlib C translation unit introduced in JUCE 9.0.1.

## GUI Editor Improvements

- Added preview and generated-code support for `ImageButton` images.
- Added support for image paint elements in the Graphics editor, including
  stretch modes.
- Added `ImageComponent` and `DrawableButton` support.
- Added SVG resource selection for `DrawableButton`.
- Added `TextEditor` placeholder text support.
- Added rotary filmstrip slider support with image, frame count, and orientation
  settings.
- Added optional AffineTransform-based scaling for GUI components, with
  scale-to-fit and keep-aspect-ratio modes.
- Added embedded custom font support: `.ttf`/`.otf` files added to the project as
  binary resources are listed in the font selectors of Label and Text paint
  elements, previewed in the editor without being installed on the system, and
  loaded from `BinaryData` in the generated code.
- Added a `Separator` component: a draggable splitter bar that resizes the two
  components either side of it. The neighbours, minimum sizes, bar colour and
  the behaviour on parent resize (both halves proportional, or one half kept at
  a fixed size) are all set in the GUI editor, and the generated code carries a
  self-contained `JucerSeparatorBar` class so no hand-written code is needed.

## Template Improvements

- Updated generated GUI Application templates so `MainComponent` can be edited
  in the GUI editor.
- Updated Plugin Basic and Plugin ARA editor templates so
  `AudioProcessorEditor` can be edited in the GUI editor.
- Updated Application - Audio templates for GUI editor compatibility.

## LookAndFeel Support

- Added project-level, GUI document-level, and per-component built-in
  LookAndFeel selection.
- Added generated-code support for selected LookAndFeel instances.
- Added bundled custom LookAndFeel support, including:
  - a bundled `IfwTabbedLookAndFeel` test LookAndFeel,
  - GUI editor preview support,
  - automatic header generation into `JuceLibraryCode`,
  - automatic generated-code includes,
  - project save/export integration.

## Apple Exporter Support

- Added Xcode exporter support for App Groups, iCloud Documents, shared
  preference read/write domains, `LSApplicationCategoryType`, and related
  `Info.plist` / entitlements generation.

## Exporter Support

- Added per-file exporter exclusions, allowing individual project files to be
  omitted from selected exporters while remaining available to others.

## Examples

- Added and updated example projects used to verify GUI editor behaviour,
  LookAndFeel selection, scaling, and generated-code output.

## Built-in git

- `Projucer/Source/Git/jucer_GitCommand.cpp` translates a git command line into
  libgit2 calls and runs it inside the editor process, so version control works on
  iOS where no shell exists.
- The AI agent gets a `git` tool wired straight to it; on iOS `exec_command` also
  routes git through the same code.
- Submodules are supported (status/add/init/update/sync/set-url/set-branch and
  `clone --recursive`); `foreach` is not, as it needs a shell.
- HTTPS with a Keychain-stored token only; merges are fast-forward only.
- Build the static libraries with `scripts/build_libgit2.sh`, check them with
  `scripts/run_git_selfcheck.sh`.

## AI chat sessions

- Each conversation is appended to `<project>/.projucer/ai-sessions/<time>-<uuid>.jsonl`,
  one JSON record per line, so it survives closing the project.
- `/resume` in the chat lists the recent conversations for the project and continues
  the chosen one, appending to the same file.
- `/compact` replaces the conversation with a model-written handoff summary plus the
  most recent user messages, writing a `compact` record so the file restores to the
  same state that is held in memory.
- The control row under the input shows how much context is left (`72% ~180K`, or just
  the amount in use for models whose window is unknown); clicking it offers compaction
  and `/resume`. The window is a per-model estimate and varies by plan, so treat the
  percentage as approximate.
