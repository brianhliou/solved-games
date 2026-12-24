/**
 * Text as the home page's filter compares it: lower case, no accents, "×" as
 * "x", no apostrophes, every other mark a space. So "dobutsu", "7x7" and
 * "nine mens" find Dōbutsu shōgi, Hex (7×7) and Nine men's morris.
 */
export const fold = (s: string) =>
  s
    .normalize("NFD")
    .replace(/\p{M}/gu, "")
    .toLowerCase()
    .replace(/×/g, "x")
    .replace(/['’]/g, "")
    .replace(/[^\p{L}\p{N}]+/gu, " ")
    .trim();
