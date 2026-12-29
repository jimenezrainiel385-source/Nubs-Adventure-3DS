# Resource format investigation

Treat extensions, filenames, and readable strings as clues only. Preserve originals and record hashes. Inspect byte-level samples, compare related files, and find the code path that consumes the data where possible. Test candidate boundaries, lengths, endian order, compression, indices, checksums, and cross-resource references against multiple examples.

Do not publish a definitive decoder until it produces repeatable output whose structure is independently validated, such as matching referenced lengths or rendering known content. Keep malformed and unknown regions explicit. Do not infer Nubs resource formats from findings about another game.
