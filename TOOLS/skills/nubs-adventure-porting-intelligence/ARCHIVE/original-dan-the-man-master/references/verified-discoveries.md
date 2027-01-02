# Recorded discoveries

These are supplied project-history claims. Treat them as **recorded findings** until the relevant current artifact and saved raw output are checked. Keep any limitations attached.

## BundleAnimation::LoadInternal

- Address `0xe6d880`; recorded name `Mortar::Bundle::BundleAnimation::LoadInternal`.
- Recorded decompilation shows `SafeCompareAndSwap` on a state, creation of `BundleAnimationWorkerJob`, setup of references to `BundleAsset`-related objects, use of `WorkGroup`, and submission with `WorkGroup::QueueJob`.
- Interpretation: evidence for asynchronous animation loading. It does not establish the resource format or all worker semantics.

## BundleAnimationWorkerJob::Begin

- Address `0xe6e088`.
- Recorded pseudocode calls `BundleAsset::GetLoadState(...)`; when state is 1, calls `AnimDataFile::LoadAnimDataFile(...)`, stores a result, and performs an indirect call on `BundleAsset`.
- This is evidence connecting this worker path to `AnimDataFile`; resolve types/indirect-call meaning from further evidence.

## Related procedures recorded

- `BundleAnimation::UnloadInternal`: `0xe6dbf0`
- `BundleAnimation::CheckForMatch`: `0xe6d828`
- `BundleAnimationReference::FetchAssetFromBundleManager`: `0xe6d4f4`

The fully qualified name was needed to locate `BundleAnimation::LoadInternal` in the recorded inventory. Search by full/partial names and addresses; a failed search is not evidence of absence.

## Tool limitation

Ghidra 12.2 was reported to have trouble recovering some AArch64 jump tables. If a warning appears, preserve it, inspect assembly and references, and do not fill missing branches from guesswork.
