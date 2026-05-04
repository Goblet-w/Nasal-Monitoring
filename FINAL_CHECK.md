# Paper Final Checklist

Use this checklist for the last pass before submission. Check the compiled PDF, not only the source files. When possible, do the passes in this order: build/PDF, consistency, figures/tables, citations, language.

## 0. Submission Basics

- [ ] The paper uses the correct venue template, page size, font size, margin, column format, and reference style.
- [ ] The paper is within the page limit, including or excluding references/appendices exactly as required by the venue.
- [ ] The title, author list, affiliations, acknowledgments, ethics statement, data/code availability statement, and conflict-of-interest statement match the submission rules.
- [ ] If the submission is anonymous, all author names, affiliations, acknowledgments, repository names, project URLs, file metadata, and self-identifying phrases are removed or anonymized.
- [ ] The final PDF, supplementary files, source package, and response letter use the required file names and formats.
- [ ] The abstract, keywords, teaser/graphical abstract, and metadata entered in the submission system match the PDF.

## 1. Build, LaTeX, and PDF Output

- [ ] The paper compiles from a clean build without errors.
- [ ] All unresolved references and citations are fixed: no `??`, `[?]`, `undefined references`, or `Citation ... undefined` warnings remain.
- [ ] Search the source for unfinished markers: `TODO`, `FIXME`, `XXX`, `TBD`, `???`, `check`, `placeholder`, `need cite`, `add ref`.
- [ ] No comments meant for coauthors or reviewers remain in the source or visible PDF.
- [ ] No visible overfull boxes, clipped lines, overlapping text, broken equations, or awkward line breaks appear in the PDF.
- [ ] All figures, tables, equations, algorithms, listings, appendices, and sections have correct labels and are referenced with the right number.
- [ ] The PDF opens correctly on another machine/viewer, pages are in the correct order, and fonts/special symbols render correctly.
- [ ] Hyperlinks, DOIs, URLs, email links, and internal cross-references are clickable and point to the right place.

## 2. Language and Sentence-Level Syntax

- [ ] Run a spell checker, but manually inspect technical terms, method names, dataset names, author names, and abbreviations.
- [ ] Read the final PDF slowly, preferably aloud, to catch missing words, duplicated words, and awkward sentences.
- [ ] Check tense consistency: related work in past/present as appropriate, method description in present/past consistently, completed experiments in past tense.
- [ ] Check subject-verb agreement, especially when the subject is long or interrupted by a phrase.
- [ ] Check singular/plural consistency for terms such as model/models, participant/participants, feature/features, result/results.
- [ ] Fix sentence fragments, run-on sentences, and comma splices.
- [ ] Check parallel structure in lists: all items should use the same grammatical form.
- [ ] Make pronouns unambiguous. Replace unclear `it`, `they`, `this`, `these`, or `which` with the exact noun when needed.
- [ ] Remove casual, vague, or exaggerated wording such as `obviously`, `simply`, `very`, `huge`, `perfect`, `easy`, unless justified.
- [ ] Use consistent spelling style throughout the paper, for example `behavior` vs. `behaviour`, `modeling` vs. `modelling`.
- [ ] Check articles (`a`, `an`, `the`) around core nouns, especially first mentions and countable nouns.
- [ ] Avoid long noun chains that are hard to parse; rewrite them with prepositions when needed.

## 3. Structure and Argument Flow

- [ ] The title accurately reflects the paper's actual contribution and scope.
- [ ] The abstract states the problem, gap, approach, evaluation, key result, and implication without adding claims not supported later.
- [ ] The introduction clearly answers: what is the problem, why does it matter, what is missing, what is proposed, and what is the evidence.
- [ ] Contributions are concrete, non-overlapping, and match what the paper actually demonstrates.
- [ ] Each section starts with enough context for the reader to know why the section is there.
- [ ] Each paragraph has one main point, and the first or last sentence makes that point clear.
- [ ] Transitions between sections do not feel abrupt; important terms are introduced before being used heavily.
- [ ] Claims in the discussion and conclusion do not overstate the evidence.
- [ ] Limitations are honest, specific, and consistent with the method and results.

## 4. Claims, Numbers, and Evidence

- [ ] Every quantitative claim in the abstract, introduction, results, discussion, and conclusion matches the exact number in the table/figure/text.
- [ ] Percentages, ratios, deltas, and relative improvements are calculated correctly.
- [ ] Sample sizes, participant counts, dataset sizes, number of tasks, number of runs, folds, seeds, and exclusions are consistent everywhere.
- [ ] Metric names are consistent and correctly defined, for example accuracy, F1, AUROC, RMSE, MAE, precision, recall.
- [ ] Directionality is correct: higher/lower is better is stated when it may be unclear.
- [ ] Units are present and consistent, for example seconds, minutes, milliseconds, tokens, lines of code, percentage points.
- [ ] Statistical tests, p-values, confidence intervals, effect sizes, and significance markers are reported consistently.
- [ ] The text does not claim significance, superiority, causality, or generality unless the analysis supports it.
- [ ] Baselines, ablations, variants, model names, and experimental settings use exactly the same names across the paper.
- [ ] Negative, null, or mixed results are described accurately and not hidden by selective wording.

## 5. Method and Experimental Details

- [ ] The method description contains enough detail for a reader to understand what was done without guessing.
- [ ] The pipeline/order of operations is consistent across the method text, figures, tables, and appendix.
- [ ] Dataset/task descriptions include source, selection criteria, preprocessing, splits, labels, and exclusions when relevant.
- [ ] Training/evaluation details include model versions, prompts, hyperparameters, hardware, random seeds, number of trials, and stopping criteria when relevant.
- [ ] Human-subject details include recruitment, demographics, compensation, consent, ethics/IRB status, task procedure, and exclusion criteria when relevant.
- [ ] The evaluation metrics match the research questions.
- [ ] Any use of AI tools, generated data, annotation support, or external services is disclosed according to the venue policy.
- [ ] Threats to validity/limitations mention the main internal, external, construct, and reproducibility risks.

## 6. Figures

- [ ] Each figure is necessary and is referenced in the main text before or near where it appears.
- [ ] The figure number, caption, legend, axis labels, values, units, and terminology match the text.
- [ ] Names, values, units, x-axis labels, and y-axis labels are internally consistent within each figure.
- [ ] Names, values, units, x-axis labels, and y-axis labels are consistent across related figures.
- [ ] Names, values, units, x-axis labels, and y-axis labels are consistent with the paper text, tables, and appendix.
- [ ] Captions are self-contained: a reader can understand what is plotted, what the groups mean, and what the key takeaway is.
- [ ] If the venue requires figure descriptions or alt text, every figure has one, and it is not just a copy of the caption.
- [ ] All subfigures are labeled correctly, and the text refers to the correct subfigure letter.
- [ ] Colors, line styles, markers, and legend entries are distinguishable in grayscale and for color-blind readers when possible.
- [ ] Font sizes are readable at final PDF scale.
- [ ] No figure is blurry, pixelated, stretched, cropped, or missing important labels.
- [ ] Bar charts, box plots, error bars, confidence intervals, and significance markers are explained.
- [ ] Figure order and visual style are consistent across the paper.
- [ ] Screenshots have no private information, irrelevant browser UI, or inconsistent redaction.

## 7. Tables

- [ ] Every table is referenced in the text and placed close to the relevant discussion.
- [ ] Table captions are self-contained and explain the task, metric, dataset, and comparison when needed.
- [ ] Column names, row names, metric names, units, and abbreviations are consistent with the text and figures.
- [ ] Numeric precision is consistent and not misleading.
- [ ] Bold, underline, italics, arrows, and significance markers are explained and applied consistently.
- [ ] The best/worst values are highlighted correctly.
- [ ] Totals, averages, percentages, and ranks are correct.
- [ ] Tables fit within the page/column without tiny unreadable text or overlapping content.
- [ ] Empty cells, `N/A`, `-`, and missing values have clear meaning.
- [ ] Tables are real tables, not low-resolution images, unless the venue explicitly allows that format.

## 8. Abbreviations and Terminology

- [ ] Each abbreviation is defined at first use in the abstract if used there, and again at first use in the main text if needed.
- [ ] Abbreviations are used only when they improve readability; uncommon one-time abbreviations are spelled out instead.
- [ ] The same concept uses the same term throughout the paper.
- [ ] Similar terms are not accidentally mixed, for example task/user/study/experiment/trial/session.
- [ ] Method, system, dataset, metric, and baseline names have consistent capitalization and hyphenation.
- [ ] Plural abbreviations are formed consistently, for example `LLMs`, `APIs`, `RQ1-RQ3`.
- [ ] Research questions, hypotheses, and contribution labels are numbered consistently and referenced correctly.

## 9. Citations and References

- [ ] Every factual claim that needs support has a citation.
- [ ] Every citation in the text appears in the reference list, and every reference-list item is cited in the text if the venue requires it.
- [ ] Citation placement is correct: citations support the sentence or clause they are attached to.
- [ ] Related work citations are grouped logically and do not interrupt readability.
- [ ] Seminal, recent, and directly competing work are cited where appropriate.
- [ ] Reference formatting follows the required style exactly.
- [ ] Author names, title capitalization, venue names, years, page numbers, DOIs, URLs, and access dates are correct.
- [ ] Published versions are cited instead of preprints when available.
- [ ] Self-citations are anonymized if required by the venue.
- [ ] No citation is used to support a stronger claim than the cited work actually supports.

## 10. Equations, Algorithms, and Code Terms

- [ ] Every symbol in an equation is defined before or immediately after the equation.
- [ ] Symbols are used consistently across equations, text, tables, and figures.
- [ ] Equation numbering and references are correct.
- [ ] Algorithm inputs, outputs, variables, and steps match the method description.
- [ ] Pseudocode is readable at final PDF scale.
- [ ] Code identifiers, package names, APIs, commands, and file names use monospace consistently if required by the style.
- [ ] Mathematical notation does not conflict with abbreviations or variables used elsewhere.

## 11. Formatting and Style Consistency

- [ ] Headings follow a consistent capitalization style.
- [ ] Figure, table, equation, section, appendix, and algorithm references use a consistent style.
- [ ] Lists use consistent punctuation and capitalization.
- [ ] Numbers are formatted consistently, for example `5`, `five`, `5.0`, `5%`, `5 percentage points`.
- [ ] Dashes, hyphenation, parentheses, quotes, and apostrophes are used consistently.
- [ ] No widows/orphans, isolated headings, or large blank spaces appear in the final PDF.
- [ ] Footnotes are necessary, short, and formatted correctly.
- [ ] Appendix and supplementary references from the main text are correct.
- [ ] The conclusion does not introduce new results, methods, datasets, or citations that should have appeared earlier.

## 12. Revision-Specific Checks

- [ ] Every change promised in the response letter is actually present in the paper.
- [ ] Reviewer-facing changes did not introduce contradictions with older text.
- [ ] New figures, tables, experiments, or citations are integrated into the narrative, not just appended.
- [ ] The response letter and revised manuscript use the same terminology, numbers, section names, and figure/table numbers.
- [ ] Any text copied from the response letter has been rewritten to fit the paper's tone.

## 13. Final Manual Scan

- [ ] Read the abstract, introduction, figure captions, table captions, and conclusion as a standalone mini-paper. They should tell one consistent story.
- [ ] Search for common embarrassing leftovers: `left`, `right`, `below`, `above`, `former`, `latter`, `as shown in the following`, and verify they still point to the right content.
- [ ] Search for repeated words and missing spaces around citations, references, equations, and punctuation.
- [ ] Zoom out and inspect every page for visual problems before reading details.
- [ ] Ask one person who has not edited the paper recently to skim the final PDF for obvious issues.
- [ ] Upload the exact final PDF once, download/preview it from the submission system, and confirm it is the same file you intended to submit.
