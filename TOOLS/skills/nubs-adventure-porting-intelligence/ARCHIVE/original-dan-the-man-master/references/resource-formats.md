# Resource format investigation

Treat file extensions and readable strings as clues only. Preserve the original and record its hash. Inspect byte-level samples and compare similar files. Seek the code path that consumes the data and trace how it uses fields and offsets. Test candidate boundaries, lengths, endianness, compression, indices, checksums, and cross-resource references against multiple examples.

Do not publish a definitive decoder until it produces repeatable output whose structure is independently validated (for example, by matching referenced lengths/indices and rendering known content). Keep malformed/unknown regions explicit. `Dan.xml.pack` is not proven to be XML; the observed identifiers in project context do not define its binary layout.
