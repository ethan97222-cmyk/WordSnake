# Guess vocabulary source

- Source: https://github.com/dwyl/english-words/blob/master/words_alpha.txt
- Retrieved: 2026-12-02
- Transformation: keep exactly five ASCII letters; uppercase, deduplicate, sort.
- Result: 15,921 entries in include/GuessWords.inc, compiled into the game.
- Repository license: WORD_LIST_LICENSE.txt (Unlicense), copied from the source repository.
- Source README also retains a notice about the original dataset copyright; see https://github.com/dwyl/english-words.
- This broad vocabulary includes uncommon words and inflections. It is not an official Wordle list. The familiar answer pool is unchanged.

## Explicit inflections (2026-12-03)

include/GuessInflections.inc contains manually reviewed five-letter noun plurals and third-person singular verb forms. It includes BLOGS, VLOGS and MEMES, which were missing from the bundled source subset. Existing valid forms are retained. No blanket suffix rule is used; only exact listed words are accepted.
