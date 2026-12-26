# Checking a preview

Run the offline audit beside a completed pack. Keep its JSON report and
masters.js from the same build. From the repository root, run

```sh
d=build/native/hd
"$d/venv/bin/python" native/desktop/hd/audit_pack.py "$d/preview.hd"
```

This reads each reference and replacement, checks the two stored CRCs per
record and checks the glyph payload CRC. It does not change the game or pack.
The CSV beside the pack lists the PNG stems and reference keys. Paste a key
into the search field in the New HD artwork view to compare the exact image.

The audit reduces the replacement to the original grid by averaging
premultiplied color and coverage. Lost counts pixels that went from at least
192 alpha to below 32 on a 0–255 scale. Gained counts the reverse. Alpha
and RGB are mean absolute differences over pixels visible in either image.
These numbers help find things to inspect. They cannot certify resemblance.
Typesetting commonly moves many individual pixels even with a good fit.

## Reviewing a family

- Compare at game size, then isolate individual cells over light and dark
  backgrounds. Check animated mouth and eye combinations over the body.
  On FACE expression sheets the eighth entry holds placement coordinates.
- Compare both outer edges and interior gaps. A larger disc source can lack
  the smaller version's clothes, silhouette backing or bottom rows. The
  status-only repairs in status_art.py run after placement and recoloring.
- Read text against the disc or translation before setting it. A sheet may
  include unrelated panels. Keep a copy of those areas and check their
  boundaries when replacing one panel. signs.py handles the shop window.
- Test in a scene that uses the asset. For a temporary substitution, keep
  that test pack separate and record the slot used. Review the actual
  output again after putting the revised sheet into the full preview.
- Keep source artwork and pack files local. Record which hashes changed,
  unresolved artifacts and the captures used to make the decision.
