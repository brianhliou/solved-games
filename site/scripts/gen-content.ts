// Generate the site's pages from the structured data in ../data/.
// The pages are the repo's own generated pages (scripts/pages.ts, the same
// renderer behind games/*.md, families/*.md and pages/*.md on GitHub), with
// their repo-relative links rewritten to site routes. Regenerated on every
// build (predev/prebuild), gitignored, never hand-edited.
//
//   node scripts/gen-content.ts
//
// Output (under src/content/docs/):
//   games/<genre>/<id>.md     one page per game, and per open problem with no game page
//   open-problems.md, engines.md, progress.md
//   engines/<id>.md           one page per engine
//   ../generated/home.json    the home page's data: every verified game by family, the open problems, and the newest progress lines
// and copies data/diagrams/ to public/diagrams/.
//
// The repo's per-family pages (families/<genre>.md) have no site page since
// 2026-10-25: the home table holds the same rows, so a family link goes to the
// family's heading there (/#<genre>).

import { cpSync, existsSync, writeFileSync, mkdirSync, rmSync } from "node:fs";
import { fileURLToPath } from "node:url";
import { dirname, join, posix } from "node:path";
import { GENRE_ORDER, citeLabel, loadData, newestProgress, openPath, render } from "../../scripts/pages.ts";
import { fold } from "../src/lib/fold.ts";

const ROOT = join(dirname(fileURLToPath(import.meta.url)), "..", "..");
const DOCS = join(ROOT, "site", "src", "content", "docs");
const HOME = join(ROOT, "site", "src", "generated", "home.json");
const DIAGRAMS = join(ROOT, "data", "diagrams");
const SITE = "https://solvedgames.brianhliou.com";
const REPO = "https://github.com/brianhliou/solved-games/blob/main";
const GENERATED_DIRS = ["games", "genres", "engines"];
const GENERATED_FILES = ["open-problems.md", "engines.md", "progress.md"];

const RESULT_LABEL: Record<string, string> = {
  "first-player-win": "First player wins",
  "second-player-win": "Second player wins",
  draw: "Draw",
  "no-forced-win": "No forced win",
};
/** " (3 players)" for a game of more than two players, else nothing. */
const playersNote = (g: { players?: number }) => (g.players && g.players > 2 ? ` (${g.players} players)` : "");

// Cross-links from a game page up to its family hub (a hand-written page with an explorer).
const FAMILY_BY_ID: Record<string, { label: string; href: string }> = {
  y: { label: "the Y connection family", href: "/families/y/" },
};
const FAMILY_BY_GENRE: Record<string, { label: string; href: string }> = {
  morris: { label: "the morris (mill) family", href: "/families/morris/" },
};

const data = loadData(ROOT);
const { pages } = render(data, new Date().toISOString().slice(0, 10));

const genreOf = new Map<string, string>();
for (const g of data.games) genreOf.set(g.id, g.genre);
for (const e of data.open) if (!e.related_game) genreOf.set(e.id, e.genre);
// A family with no verified game has no heading in the home table (Games of
// chance holds only Backgammon's open entry), so its links go to Open problems.
const tableGenres = new Set(data.games.filter((g) => g.verified).map((g) => g.genre));
const genreTitle = (slug: string) =>
  (GENRE_ORDER.find((g) => g.slug === slug)?.title ?? "Other").replace(/\*/g, "");

/** Site route for a repo path, or undefined when the path has no page on the site. */
function routeOf(repoPath: string): string | undefined {
  if (repoPath === "README.md") return "/";
  let m = repoPath.match(/^games\/([^/]+)\.md$/);
  if (m) return genreOf.has(m[1]) ? `/games/${genreOf.get(m[1])}/${m[1]}/` : undefined;
  m = repoPath.match(/^families\/([^/]+)\.md$/);
  if (m) return tableGenres.has(m[1]) ? `/#${m[1]}` : "/#open-problems";
  m = repoPath.match(/^engines\/([^/]+)\.md$/);
  if (m) return `/engines/${m[1]}/`;
  m = repoPath.match(/^pages\/([^/]+)\.md$/);
  if (m) return `/${m[1]}/`;
  m = repoPath.match(/^data\/diagrams\/([^/]+\.svg)$/);
  if (m) return `/diagrams/${m[1]}`;
  return undefined;
}

/** Rewrite each relative Markdown link in a page written at `from` (a repo path). */
function relink(md: string, from: string): string {
  return md.replace(/\]\(([^)\s]+)\)/g, (whole, target: string) => {
    if (/^(https?:|mailto:|#|\/)/.test(target)) return whole;
    const [path, anchor] = target.split("#");
    const repoPath = posix.normalize(posix.join(posix.dirname(from), path));
    // The README's family index is the site's home table.
    if (repoPath === "README.md" && anchor === "families") return "](/)";
    const route = routeOf(repoPath);
    if (route) return `](${route}${anchor ? `#${anchor}` : ""})`;
    return `](${REPO}/${repoPath}${anchor ? `#${anchor}` : ""})`;
  });
}

/** A repo page as a site page: front matter for the title, no generated-by comment or H1. */
function sitePage(md: string, from: string, description: string, after?: string): string {
  const lines = md.split("\n");
  if (lines[0].startsWith("<!-- GENERATED")) lines.splice(0, 1);
  while (lines[0] === "") lines.shift();
  const title = lines.shift()!.replace(/^# /, "").replace(/\*/g, "");
  while (lines[0] === "") lines.shift();
  // The breadcrumb line stays first; anything extra goes right under it.
  if (after) lines.splice(1, 0, "", after);
  const front = ["---", `title: ${JSON.stringify(title)}`, `description: ${JSON.stringify(description)}`, "---", ""];
  return front.join("\n") + relink(lines.join("\n"), from);
}

function gameDescription(id: string): string {
  const g = data.games.find((x) => x.id === id);
  if (!g) {
    const e = data.open.find((x) => x.id === id)!;
    return `${e.name}: an open problem. Solved so far: ${e.solved_up_to}`;
  }
  const result = (RESULT_LABEL[g.result] ?? g.result) + playersNote(g);
  return `${g.name}: ${result.toLowerCase()} — ${g.strength}${g.approximate ? ", approximate" : ""} solution${g.year ? ` (${g.year})` : ""}.`;
}

/** The first link in a record's `resources.explorer`; a page of this site becomes a site path. */
function explorerOf(g: (typeof data.games)[number]): string | undefined {
  const first = [g.resources?.explorer ?? []].flat()[0];
  const url = typeof first === "string" ? first : first?.url;
  return url?.startsWith(`${SITE}/`) ? url.slice(SITE.length) : url;
}

// --- generate ---
rmSync(join(ROOT, "site", "public", "diagrams"), { recursive: true, force: true });
if (existsSync(DIAGRAMS)) cpSync(DIAGRAMS, join(ROOT, "site", "public", "diagrams"), { recursive: true });
for (const d of GENERATED_DIRS) rmSync(join(DOCS, d), { recursive: true, force: true });
for (const f of GENERATED_FILES) rmSync(join(DOCS, f), { force: true });

const write = (rel: string, body: string) => {
  mkdirSync(dirname(join(DOCS, rel)), { recursive: true });
  writeFileSync(join(DOCS, rel), body);
};

let count = 0;
for (const [repoPath, md] of pages) {
  if (repoPath.startsWith("families/")) continue;
  const route = routeOf(repoPath);
  if (!route) throw new Error(`no site route for generated page ${repoPath}`);
  const rel = `${route.replace(/^\/|\/$/g, "")}.md`;
  let description: string;
  let after: string | undefined;
  const game = repoPath.match(/^games\/([^/]+)\.md$/)?.[1];
  if (game) {
    description = gameDescription(game);
    const fam = FAMILY_BY_ID[game] ?? FAMILY_BY_GENRE[genreOf.get(game)!];
    if (fam) after = `Part of [${fam.label}](${fam.href}) — see the family page for the scaling table and a playable explorer.`;
    count++;
  } else if (repoPath.startsWith("engines/")) {
    const e = data.engines.find((x) => `engines/${x.id}.md` === repoPath)!;
    description = `${e.name}: a ${e.kind} for ${e.games.length ? e.games.length + " game(s) in this list" : "games outside this list"}, with the evidence for its strength.`;
  } else if (repoPath === "pages/open-problems.md") {
    description = "Games and board sizes with a published partial result and a named next step.";
  } else if (repoPath === "pages/progress.md") {
    description = "Every new result, correction and re-check in the record, newest first, with credit.";
  } else {
    description = "Programs that play or solve the games listed here, each with the evidence for its strength.";
  }
  write(rel, sitePage(md, repoPath, description, after));
}

// The home table: every verified game, grouped by family in the repo's order and
// sorted by year inside a family (as the README's index is), then the open problems.
const STRENGTH = { "ultra-weak": "Ultra-weak", weak: "Weak", strong: "Strong" } as const;
const verified = data.games.filter((g) => g.verified);
const families = GENRE_ORDER.filter((f) => verified.some((g) => g.genre === f.slug)).map((f) => ({
  title: genreTitle(f.slug),
  slug: f.slug,
  games: verified
    .filter((g) => g.genre === f.slug)
    .sort((a, b) => (a.year ?? 0) - (b.year ?? 0) || a.name.localeCompare(b.name))
    .map((g) => ({
      name: g.name,
      href: routeOf(`games/${g.id}.md`)!,
      result: (RESULT_LABEL[g.result] ?? g.result) + playersNote(g),
      strength: STRENGTH[g.strength] + (g.approximate ? " (approximate)" : ""),
      cite: citeLabel(g),
      selfArchived: g.evidence === "self-archived",
      explorer: explorerOf(g),
      // What the filter box matches.
      search: fold([g.name, ...(g.also_known_as ?? []), genreTitle(f.slug), RESULT_LABEL[g.result] ?? g.result, g.strength, g.solved_by, citeLabel(g)].join(" ")),
    })),
}));
const open = data.open.map((e) => {
  const [path, anchor] = openPath(e, 0).split("#");
  return {
    name: e.name,
    href: routeOf(path)! + (anchor ? `#${anchor}` : ""),
    solvedUpTo: e.solved_up_to,
    search: fold([e.name, genreTitle(e.genre), ...e.history.map((h) => h.credit)].join(" ")),
  };
});
// The newest lines of the progress log (the README shows ten).
const progress = newestProgress(data, 3).map((p) => {
  const g = data.games.find((x) => x.id === p.id);
  const href = g ? routeOf(`games/${g.id}.md`) : open[data.open.findIndex((e) => e.id === p.id)]?.href;
  if (!href) throw new Error(`progress line for "${p.id}" matches no game or open record`);
  return { date: String(p.date), href, what: p.what, credit: p.credit, url: p.url };
});
mkdirSync(dirname(HOME), { recursive: true });
writeFileSync(HOME, JSON.stringify({ families, open, progress, games: verified.length }, null, 2));

console.log(`[gen-content] ${count} game pages, ${data.engines.length} engine pages, ${GENERATED_FILES.length} other pages → ${DOCS}`);
