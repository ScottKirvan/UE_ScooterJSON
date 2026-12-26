# Contributing to UE_ScooterJSON

First off, thank you for considering contributing to UE_ScooterJSON! It's people like you that make this plugin better for everyone.

## Code of Conduct

This project and everyone participating in it is governed by our [Code of Conduct](CODE_OF_CONDUCT.md). By participating, you are expected to uphold this code.

## How Can I Contribute?

### Reporting Bugs

Before creating bug reports, please check the existing issues to avoid duplicates. When you create a bug report, include as many details as possible using our bug report template.

**Guidelines for bug reports:**
- Use a clear and descriptive title
- Describe the exact steps to reproduce the problem
- Provide specific examples to demonstrate the steps
- Describe the behavior you observed and what you expected to see
- Include screenshots or Output Log excerpts if applicable
- Note your environment (OS, Unreal Engine version, plugin version)

### Suggesting Enhancements

Enhancement suggestions are tracked as GitHub issues. When creating an enhancement suggestion, use our feature request template and include:

- A clear and descriptive title
- A detailed description of the proposed feature
- Examples of how the feature would be used
- Why this enhancement would be useful

### Pull Requests

**Before submitting a pull request:**

1. Fork the repository and create your branch from `main`
2. If you've added code, add tests if applicable
3. Ensure your code follows the existing style
4. Make sure your commits follow the commit message conventions below
5. Update documentation as needed

## Commit Message Conventions

This project uses [Conventional Commits](https://www.conventionalcommits.org/) with [Semantic Versioning](https://semver.org/). Release-Please reads your commit messages to determine the next version number and generate the CHANGELOG automatically — so the type prefix matters.

| Prefix | Effect | Use for |
|--------|--------|---------|
| `feat:` | Bumps **MINOR** version | New features |
| `fix:` | Bumps **PATCH** version | Bug fixes and corrections |
| `docs:` | No version bump | Documentation only |
| `chore:` | No version bump | Maintenance, generated files |
| `refactor:` | No version bump | Code restructuring |
| `test:` | No version bump | Adding or updating tests |
| `feat!:` / `fix!:` / `xxx!:` | Bumps **MAJOR** version | Breaking changes |

**Examples:**
```
feat: add a Get Field Type node
fix: keep non-ASCII text when appending to a file
docs: update installation instructions
feat!: rename Blueprint node categories
```

> **Tip:** When in doubt between `feat:` and `fix:`, use `fix:` — it's the right call for corrections to existing behavior even when they close a tracked issue.

## Pull Request Process

1. Update the [User Guide](docs/guide/) if your change affects user-facing behavior
2. CHANGELOG.md is updated automatically by Release-Please — do not edit it manually
3. The PR will be merged once approved by a maintainer
4. Your PR should pass all CI checks and have no merge conflicts

## Development Setup

1. Fork and clone the repository into the `Plugins` folder of an Unreal Engine C++ project (UE 4.27 or 5.4–5.9)
2. Create a new branch for your feature or fix: `git checkout -b feat/your-feature origin/main`
3. Make your changes, with automation tests, and build the project
4. Run the tests
5. Submit a pull request

### Building and testing from the command line

Windows paths are shown. To build the host project's editor target, which also compiles the plugin in place:

```
"<UE_PATH>\Engine\Build\BatchFiles\Build.bat" <Project>Editor Win64 Development -Project="<path>\<Project>.uproject" -WaitMutex
```

To run the automation tests in `Source/ScooterJSON/Private/Tests/` (on UE 4.27, the executable is `UE4Editor-Cmd.exe`):

```
"<UE_PATH>\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "<path>\<Project>.uproject" -ExecCmds="Automation RunTests ScooterJSON;Quit" -TestExit="Automation Test Queue Empty" -unattended -nullrhi -nosplash -nosound -NoLiveCoding -abslog="<path>\test.log"
```

To package the plugin, keep the output path short because deep paths exceed Windows' 260-character limit:

```
"<UE_PATH>\Engine\Build\BatchFiles\RunUAT.bat" BuildPlugin -Plugin="<path>\ScooterJSON.uplugin" -Package="D:\sub\out" -TargetPlatforms=Win64 -Rocket
```

To work on the documentation site:

```
cd docs
npm ci
npx vitepress dev     # live preview
npx vitepress build   # production build; fails on dead links
```

## Project Structure

```
UE_ScooterJSON/
├── .github/
│   ├── gitignore-templates/    # Ready-to-use .gitignore files
│   ├── release-please/         # Release-Please config and version manifest
│   └── workflows/              # GitHub Actions workflows
├── assets/
│   └── media/                  # Images and logos
├── Config/                     # Core Redirects from the old ScooterUtils paths
├── docs/                       # VitePress documentation site
│   ├── .vitepress/             # VitePress config and theme
│   └── index.md                # Docs home page
├── notes/                      # CHANGELOG, VERSION, TODO
├── Source/
│   └── ScooterJSON/            # Runtime module: the nodes and their automation tests
├── CLAUDE.md                   # AI agent context (optional)
├── CODE_OF_CONDUCT.md
├── CONTRIBUTING.md             # This file
├── LICENSE.md
├── README.md
└── ScooterJSON.uplugin         # Plugin descriptor
```

> **Note:** Issue templates, PR templates, and funding config live in the org-level [`ScottKirvan/.github`](https://github.com/ScottKirvan/.github) repo and apply here automatically via GitHub's community health file fallback.

## Compatibility

Blueprints refer to these nodes by class, function, parameter, and enum value name, so renaming any of them breaks saved graphs. `Config/DefaultScooterJSON.ini` redirects the old ScooterUtils class and enum paths to this plugin; keep those entries permanently. `BuildPlugin` only packages that file because `Config/FilterPlugin.ini` lists it. The `ScooterJSON.Compatibility` tests guard both.

## Questions?

Feel free to open an issue or reach out via:
- [LinkedIn](https://www.linkedin.com/in/scottkirvan/)
- [Discord](https://discord.gg/TN6XJSNK5Y)

Thank you for your contributions!
