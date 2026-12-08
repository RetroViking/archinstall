# Shell style
The scripts imitate V7 Unix on purpose, as a tribute (examples in ~/myfile.txt). Keep `test`, backticks, `expr`, `for x do`, `if …; then : else … fi`, `if test …; then … fi` around one command, `find … -exec rm {} \;`, pipelines continued on a line starting with `|`, and long commands with one option per line. Don't rewrite these as `&&`/`||` lists or merged calls; propose it instead. The cleanliness checklist still applies to everything else.

# Live copies
`local/` is installed by copying it to ~/local, so the running scripts and configs are copies, not links: edit both, after checking with `cmp` that they matched. Live copies keep private values the repo scrubs (transadd's D and S): sync those by patching, never by copying the repo file over them. Claude's config stays in ~/.claude until .zprofile's CLAUDE_CONFIG_DIR is live.
