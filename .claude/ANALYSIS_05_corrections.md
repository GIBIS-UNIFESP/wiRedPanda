# Plan 5: the corrections analysed (workflow wf_8ddea42f-792, 2026-12-10)

The record of the workflow run over the ten corrected recommendations of `REVIEW_05_reference_rounds.md` ("is all
that the MOST proper?"), churn not a concern. Each question had an analyst, three adversarial critics (churn and cost
avoidance, consistency with the spec and the rulings, evidence) and a synthesiser; one critic then read the ten
syntheses together. Read-only: no agent edited, built or ran anything, so every probe named below is still to run.
The summary, the spot checks and the rulings this asks for are in the review's section "The corrections analysed".
This file keeps the syntheses and the cross-item critic verbatim; the analyses and critiques are in the run's journal.
Where the section below corrects a synthesis, the correction holds.

## Corrected since (validation of 2026-12-25)

Each was read against the archived reference (`archive/2026-12-21/05-semantics`), the new stack and plan 6. The rows
that build from them carry them too.

- **P5.4d+P5.4e, the fallback's refusals.** `setParam()` also returns false for a value the parameter already has, so
  its return is no sign of a refusal: a portable file keeps an all-false truth table, which would count as an error in a
  correct IC. The fallback asks the spec's `accept` about each keyed value and counts an empty answer.
- **(g), a delay changed to 0 at a rebuild.** "Keeps its pending publication at its scheduled time" holds only where the
  new delay is above 0. A node with delay 0 publishes at once and never replaces what is pending, so the old value lands
  over a newer one, and a flip-flop keeps the wrong output (a 1 due at 30, delay set to 0 at 11, a 0 sampled at 13: Q
  goes to 1 at 30 with 0 stored). One rule for a rebuild and a mode switch: a survivor whose new delay is 0 lands its
  pending publication in the next instant, as the review's item (b) has it for a switch; any other keeps it until a
  newer result replaces it. The planned test gets a newer result in between, for the rebuild and for the switch.
- **Item 5, what publishes.** Zero-delay loops publish after a round as memory nodes do (plan 6 §2.5), and the bound and
  the fallback left them out. A latch of gates that reads a slot moving at will publishes a pulse in every round, so the
  fallback as written does not end the instant; and N such latches in a chain take N + 1 rounds with no memory node, so
  max(H0, k·M + c) does not keep them exact. M counts the memory nodes and the zero-delay loops' slots, "no memory
  cycle" reads "no cycle of memory nodes and loops", and P14's remedy is the longest path in the graph of both. Past the
  limit a loop's slot follows the memory nodes' rule: it publishes the Unknown that moves at will once, then nothing
  until the instant ends. P14, P15, `testInstantLimitFallsBackSoundly` and `testAcyclicInstantNeverReachesTheLimit` each
  get a latch of gates (one reading the marked slot, and a chain longer than H0), a round cap, and a mutant that leaves
  the loops out.
- **Item 5, Floyd and Brent.** The ground given, that they move the trip round, holds only for tripping where the search
  meets. An instant depends on nothing but its start state, so replaying it from a kept start state gives the exact
  first repeat, in constant memory, for about three to four times the rounds. It is an option beside the delta log, for
  plan 7 to time.
- **P5.4f, the resolver's base name.** Since P2.141 the app tries the base name only where the enclosing definition's
  `fileBackedICs` does not list the file. The order for a nested IC is: the exact key; the base name, for a name the
  enclosing definition does not list; then the file. `PandaFile` already holds the list, in the metadata it reads whole.
  `testBlobShadowsSameNamedFile` splits: a listed file wins, an unlisted one gives way to the blob.
- **(f), the reachable morph.** A memory morph between different port counts is reached through the MCP command and
  through the context menu on a mixed selection (a D and a JK flip-flop, the menu opened on the JK), whose choice
  applies to every selected element. The next and previous type shortcuts pair only types of equal counts.
- **T8+P5.7c, a loop's value set.** A race inside a zero-delay loop settles by ternary iteration, so "the values its
  orders give" would be {Unknown} and a reader could publish a level one outcome contradicts, whether or not the two
  pulses stay. A loop's divergent Unknown carries 0, 1 and Unknown; only ties and merges of disagreeing orders carry
  their orders' values. The circuit, a NOR latch both of whose sides one switch releases, joins probe V, expecting
  Unknown.
- **P5.6d, what M2 promises.** A feedback wire that changes no value still delays its loop by a round (§2.15's round
  barrier), under M1 too: a D flip-flop with D = And(x, h) and clock x stores Unknown with h = VCC and 0 with h =
  Or(And(x, h), VCC). M2's sentence holds for pulses and causes only, and `testFeedbackThatChangesNoValueChangesNothing`
  is named for those; the flip-flop is a stated consequence of §2.15.
- **P5.6d, what M2 rewrites.** Four texts, not one clause: §2.5's cause clause, §2.7, §2.15's sentence on loops and
  §4.6's per-member publication. §2.5's gate rule, §2.8 and the A-alone tier belong to the second question.
- **P5.6d, the holes' circuits (P3).** They show a hole only from the right start. Two rises at T = 1 are two moves; the
  third needs the preset the item's test names. The T flip-flop starts with Q high, is read through ~Q, or has the
  preset; the Xor starts at 1 or is read through a Not.
- **P5.6d, the oracle's joint publication.** One cause per (loop, the step's cause) lets the next round apply one slot's
  two steps in either order, so readers can end on a value the loop has left, and a sound reference is called unsound.
  In each branch a loop is one cause whose steps come in that branch's order, the slots moved at one step together.
  Cases for P6.9: g = And(e1, h), s = Xor(g, e2), h = Or(s, VCC) with e1 and e2 rising together, and a NOR latch whose S
  and R rise together.
- **P5.6d, cause tokens.** Three places take a cause for a node index: the tie code
  (`ReferenceSimulator.cpp:1546-1551`), `trip()` (1652) and the rebuild's `follow()` (1372), which must carry a loop's
  token to the surviving loop. M2's tests include a trip with a loop in its cycle and a rebuild with a loop's
  publications in flight.
- **P5.6d, `testLoopHazardThatChangesNoOutcomeDoesNotPulse`.** Its T flip-flop holds, it does not toggle once: h is
  always 1, so m = Xor(x, Not x) is 1 at both levels of x and under M2 never moves. Its mutant, the path stepped at A,
  reads Unknown.
- **P5.13a, the #880 probe.** A NOR latch at power-on Unknown has both inputs low and nothing to release; one held from
  both sides starts at 0 and 0, which is the in-tree `racedLatch`, a case the covering rule already covers. The probe is
  a latch at power-on Unknown that one order sets and the other resets, for example S = And(a, Not b) and R = And(b, Not
  a) with a and b both low and raised in one tick, read through an Or of itself at 32 ns that clocks an SR flip-flop.

## The syntheses

### P5.4d+P5.4e  changed=True confidence=medium ruling=True

#### finalRecommendation
Rewrite the reference so it uses one record form at every level (option C's core), with five corrections taken from the critiques.

The core, as the corrected proposal has it:
- The top-level scene is converted into records in one place, at the reference's boundary.
- Every IC definition, at every depth, is parsed by PandaFile into the same records.
- No Element scenes are built for definitions, and an IC record never gets an Element.
- The netlist, places, rebuild keys and nodes are built only from records.
- Wires are joined by serial key. A malformed wire is a counted error, never a qFatal.
- Each definition is parsed once per (absolute path, bytes) per netlist and shared by its instances.

Correction 1: where definition bytes come from. Take every definition's bytes, the top-level IC's own and each nested one, from the scene IC's IC::filesRead() (App/Element/IC.h:81-82), keyed by absolute path. Do not read them from disk with QFile. These are the exact bytes the engine built that instance from, whether they came from disk, the file cache, the document's saved copy or a snapshot's carried file. definitionsOf() and the §2.14 key hash these bytes, so "the definitions it was built from" holds literally.
- The reference's own PandaFile still parses them, so no parser, serializer or ICLoader code is shared.
- The user confirms that "bytes the IC recorded" fits the 2026-11-03 second-reader ruling.
- A nested path missing from filesRead is a counted reference limit.

Correction 2: type semantics come from pure descriptor functions (C'), not a transient Element. Refactor plan 3's descriptor so these are pure functions of (type, input count, output count, typed parameters):
- each port's semantic attributes (defaultStatus, required);
- ParamSpec::accept;
- sourceLevel.

Layout (names, positions, body height) stays on the Element, and the Element calls the same functions. The checks the transient Element would skip silently are made explicit:
- A record's counts are checked against the type's [min,max] and the Demux's coupled counts.
- A parameter of the wrong kind, or a value accept refuses, is a counted error.

Plan 6's definition compiler reuses the same functions. If the user rejects the product refactor, the fallback is a transient factory Element (no scene; ports sized first; every keyed parameter set through setParam). In that case the reference checks inputSize()/outputSize() after sizing and every setParam return, and counts each mismatch.

Correction 3: one source-level rule, the descriptor's. A source's level comes from the descriptor's sourceLevel at both levels:
- at the top level from the live Element (a pressed button counts);
- nested, from the record's parameters through the same function.

The one level-specific exception is §2.13's clock pin, which reads Unknown. The reference-only openPinLevel goes. It is not replaced by a new reference-only sourceLevel.

Correction 4: records carry each input's required flag (for W2) along with its default.

Correction 5: a stale nested instance is defined behaviour, not a reference error. A stale instance is an outer definition whose saved nested-instance port count differs from the nested definition's pins.
- The spec gives it behaviour and a warning, ruled after probe P2. The app's loader re-registers only the first min(saved, new) keys (App/Element/IC.cpp:269-280).
- The reference carries out that rule and raises the warning. It does not put the case in m_errorNets.
- The proposed "top-level IC whose file changed on disk" case is dropped: under correction 1 it cannot arise.

Further amendments:
- (a) The caller's temporal Delays are keyed by place (top element plus path), not by const Element*, and P5.7d(g) is coordinated with this.
- (b) Refinement (5) is withdrawn as a defect fix. The scene does not re-id elements (Scene.cpp:141-147). The index basis for inner places is chosen together with P5.7d(g). My lean: the record's id in its definition, the file's own name for an element and today's basis, not the file's record order, which (inferred) follows stacking order.
- (c) The no-loader test is replaced by a static check that the reference's sources include no ICLoader, Serialization, ElementSerializer or ICDefinition header and call no IC::load*. ICDefinition's cache would hide a parseCount() probe.
- (d) P5.4e's reach today is stated correctly: only truth tables inside ICs. The random building blocks hold none.
- (e) §4.4's first bullet is made precise, not deleted: "flattening ICs from the definition bytes each instance was built from (plan 4's IC records them), parsed by the reference's own reader".

The review's minimal fix (option A, through IC::loadFile) is rejected.

#### howItChanged
The corrected proposal's core is kept: one record form at every level, the scene converted at the boundary, no Element scenes, no loader. The corrections are:
- Definition bytes come from IC::filesRead(), not disk, which makes §2.14 literal and keeps §4.4's bullet, made precise.
- Pure descriptor functions (C') replace the transient Element, with every count or parameter refusal counted.
- A single descriptor-based sourceLevel replaces a reference-only one.
- Records carry the required flag.
- A stale nested instance becomes spec-defined behaviour with a warning, not an m_errorNets entry, and the top-level on-disk stale case is dropped.
- Delays are re-keyed by place (P5.7d(g) touched).
- Refinement (5) is withdrawn as a defect fix and deferred to P5.7d(g).
- The parseCount test is replaced by a static check.
- P5.4e's reach is restated as truth tables only.
- The P5.4f "cheap" claim is withdrawn.

#### rationale
**Mechanism (verified; the analysis and all three critiques agree).** loadDefinition builds each record with ElementFactory::buildElement in a WorkSpace of its own, per instance. It sets only the id, position, label, port counts and a Node's wirelessMode (Tests/Common/ReferenceNetlist.cpp:200-234). An IC's constraints leave its port range at 0, and setPortSize returns early outside that range (Element.cpp:903-909). A nested IC therefore has no ports. Slots are still inserted for its record keys (:225-230), so a wire to it reaches CircuitBuilder's qFatal. The keyed parameters PandaFile reads are dropped. Yet readCircuit reads ParamId::Table from each node's Element (ReferenceSimulator.cpp:448-450).

Nested Input-group elements are pins, not nodes (ReferenceSimulator.cpp:428-430). So today P5.4e changes only truth tables; the evidence critique is right. Both defects come from one design: definitions rebuilt as app Elements from a whitelist of fields, beside a second node form at the top level. Option C, one record form at every level, removes that design, so the core is kept.

**Where the critiques are right, checked against the sources myself.**

1. Definition bytes (spec critique; the churn and evidence critiques raised the same gap): adopted.
   - Verified: the reference reads the disk with QFile (ReferenceNetlist.cpp:183-187), and C kept that source.
   - Verified: the app builds an IC from cached bytes (ICLoader.cpp:152-163), from a snapshot's carried file (ICLoader.cpp:127-143), or from the document's saved copy, which "unchanged or gone, it is the definition" (IC.cpp:241-244).
   - Verified: every path records its bytes. Nested loads insert into the outer record (ICLoader.cpp:94-98, 455-468; IC.cpp:128, 326), and IC::filesRead() exposes the result as a plain QMap (IC.h:81-82).
   - So C, as proposed, reads a circuit other than the one the engine runs. That is the very ground on which the analysis rejected D.
   - filesRead shares bytes, not a parser. The 2026-11-03 ruling is about the reader ("a second .panda reader ... shares no code with Serialization or ICLoader", LEDGER:254-256), and the scene itself is already loader output accepted as the oracle's input.
   - So §4.4's first bullet should be made precise, not deleted.

2. C' over the transient Element (churn critique): adopted.
   - Verified: plan 6 compiles each definition "from plan 4's shared definition" (PLAN_06 §2.3, ~135-137).
   - Verified: "the core ... read[s] nothing through" an IC's internal elements, and plan 8's P8.15 deletes them (PLAN_06 §2.15).
   - Verified: ICDefinition holds only bytes and records (ICDefinition.h:18-48).
   - So the product's compiler needs the same function the reference needs: a record goes in, its defaults, required flags, accepted parameters and source levels come out. Otherwise it builds QGraphicsObjects per record, a running cost on students' machines.
   - The analysis's reason for rejecting C' ("plan 6 reads real Ports") is false, and its other reason was churn, which the standard excludes.
   - The transient Element also carries P5.4d's silent paths: setPortSize's early return, setParam returning false when accept refuses (Element.cpp:194-211), and applyPortCounts skipping a Demux's inputs. C' makes every refusal countable by construction.
   - It is equal or better on independence: §4.4 allows the descriptors, and the transient Element calls the same descriptor code anyway (accept is called with *this, Element.cpp:207).
   - The descriptor signatures take const Element& today (ElementTypeDescriptor.h:153-156), so this is a real refactor of plan 3's descriptors. It is not a plan 5 ruling.

3. Source levels (spec and evidence critiques): adopted.
   - Verified: Element::isOn calls descriptor.sourceLevel (Element.cpp:138-141), and powerOnLevel already uses it (ReferenceSimulator.cpp:113-122).
   - openPinLevel (ReferenceNetlist.cpp:52-69) re-implements it.
   - The analysis's refinement (2) would have added a third reading, which contradicts its own refinement (1).

4. Stale instances (spec critique): adopted.
   - Verified: the app re-registers only the first min(saved, new) keys (IC.cpp:269-280), so the case is reachable by a student.
   - The spec must give it behaviour and the reference must carry it out. Counting it with double drivers and reference limits in m_errorNets would be wrong.
   - The top-level stale-on-disk case only existed because the reference read the disk.

5. Delays (evidence critique): adopted.
   - Verified: Delays is a QHash<const Element*, qint64>, and the header says "every element inside an IC has none" (ReferenceSimulator.h:57-59, .cpp:350).
   - With records there is no nested Element*, so the API must key by place. The analysis's claim that C leaves no level-dependent semantics was false until this is changed. P5.7d(g) is touched.

6. Refinement (5) (spec and evidence critiques): adopted.
   - Verified: Scene::addItem keeps a pre-assigned id (Scene.cpp:141-147), so today's index is the id rank and is deterministic in the bytes.
   - The index basis fixes no defect. It matters only for addressing inner places (P5.7d(g)).

7. The no-loader test (evidence critique): adopted.
   - Verified: ICDefinition never re-parses or evicts a definition an instance holds (ICDefinition.h:27-28), so parseCount would not move under option A.

8. Required flag (spec critique): adopted. W2 applies at every level, and the app copies the flag onto IC pins (ICLoader.cpp:676).

9. P5.4f (churn critique): adopted. PandaFile parses no blob registry (PandaFile.h), and loadFromBlob does not record blob bytes into filesRead. So "C makes embedded ICs cheap" is false. Supporting them needs a PandaFile blob-registry reader plus the scene IC's blob bytes.

**Rejected from the analysis:** the transient Element as the primary path (it stays the fallback), the reference-only sourceLevel, file-record-order places as a defect fix, the parseCount test, and the disk source.

**Running cost:** none in the app from the reference itself. C' lowers plan 6's compile cost compared with building transient Elements, and test runtime drops (one parse per definition, no scenes).

#### rejectedOptions
- {"option": "A. Nested ports through IC::loadFile, plus a P5.4e patch", "why": "Shares ICLoader against the 2026-11-03 ruling, keeps the two-form design that caused both defects, and leaves P5.4e as a whitelist patch that the next parameter breaks again"}
- {"option": "A'. A product seam gives a hollow IC its ports from the record", "why": "Creates an object no product path makes, keeps scenes per instance, the qFatal and two node forms"}
- {"option": "B. Records for definitions only, Elements at the top", "why": "Keeps two resolvers and two readings of parameters, defaults and source levels, so the level-asymmetry class stays"}
- {"option": "C as proposed (transient Element, reference sourceLevel, disk bytes)", "why": "Disk bytes can differ from what the engine runs (ICLoader.cpp:127-163, IC.cpp:241-244). The transient Element ignores bad counts and refused parameters silently. A reference-only sourceLevel re-adds a second reading"}
- {"option": "D. Save the scene and re-read it with PandaFile", "why": "Shares Serialization, loses live scene state, and reads a different input than the engine"}
- {"option": "E. Use ICDefinition's parse", "why": "Shares the parse the ruling exists to avoid. Taking the recorded bytes (filesRead) gets the soundness without the shared parse"}
- {"option": "F. Count a wired nested IC as an error", "why": "Leaves every shipped counter/register, and the random counter block, unchecked, and P5.4e wrong"}

#### critiquesAdopted
- churn: C' (pure descriptor functions of type, counts and parameters) is most proper. Plan 6 compiles from ICDefinition records with no internal Elements (PLAN_06 §2.3, §2.15; ICDefinition.h), and the transient Element inherits the silent setPortSize/setParam/applyPortCounts paths
- churn: stale-definition detection must compare bytes, not pin counts (subsumed by taking the bytes from IC::filesRead)
- churn: P5.4f support is not cheap under C. PandaFile has no blob registry, and filesRead holds no blob bytes
- spec: take definition bytes from IC::filesRead(), not disk. §2.14's 'definitions it was built from' becomes literal, and §4.4's first bullet is made precise, not deleted
- spec: the top-level stale-on-disk case disappears. The nested saved-count mismatch gets spec behaviour plus a warning, not an m_errorNets entry
- spec+evidence: no reference-only sourceLevel. Use the descriptor's sourceLevel at both levels, with the clock-pin Unknown as the only §2.13 exception
- spec: records carry each input's required flag for W2
- spec+evidence: refinement (5)'s premise was mis-cited (Scene.cpp:141-147 keeps ids). The index basis fixes no defect and is chosen with P5.7d(g)
- evidence: Delays keyed by const Element* leaves every nested element undelayed. Key by place, and list P5.7d(g) as touched
- evidence: check every record's port counts, not only IC instances
- evidence: the parseCount no-loader test cannot fail against option A because of ICDefinition's held-definition cache. Replace it with a static include/call check
- evidence: P5.4e today affects truth tables only, and the random building blocks hold none

#### critiquesRejected
- None rejected outright. One part of the evidence lens is softened: it would keep the transient Element with post-checks. I keep that only as the fallback if the user declines the plan 3 descriptor refactor, because C' is structurally better and serves plan 6's compiler
- spec lens 'Rx with no Tx reads Unknown vs §2.2 default': valid but outside this question. Recorded as an open risk for its own ledger row, not folded in

#### rulingsTouched
- 2026-11-03 second-reader ruling: upheld, since no parser, serializer or ICLoader code is shared. Needs the user's confirmation that taking the bytes the IC recorded (IC::filesRead) is within it
- Plan §4.4 first bullet: made precise ('from the definition bytes each instance was built from, parsed by the reference's own reader'), not removed
- §2.14 / P5.8: 'the definitions it was built from' becomes literal (hash of filesRead bytes). The index-path basis is left to the P5.7d(g) coordination
- P5.7d(g) (nodes inside an IC have no delay): touched. Delays must key by place under records. The ruling on (g) itself stays open
- P5.4c: kept in substance. Its reading moves from openPinLevel onto the descriptor's sourceLevel over the record's parameters
- P5.4f (embedded ICs): not decided. The 'cheap under C' claim is withdrawn, because it needs a PandaFile blob-registry reader and access to the scene IC's blob bytes
- NEW: stale nested instance (saved port count differs from the definition's pins) gets spec behaviour and a warning. User ruling after probe P2
- NEW (not a user ruling, a plan 3 product change): the descriptor's port attributes, accept and sourceLevel become pure functions of (type, counts, parameters)

#### probesNeeded
- P1: build a TestReferenceSimulator Circuit holding a shipped level-N component that embeds level1_d_flip_flop, wired. Expect the qFatal from CircuitBuilder::connect, which confirms the mechanism and becomes the regression test. No qFatal means some other path sized the nested ports; trace it before redesigning
- P2: save outer.panda holding a wired inner.panda instance, then rewrite inner.panda with one pin fewer, then one more. Load outer in the app and inspect the instance's ports, the dropped connections and any warning or log. That outcome grounds the §2.13 stale rule the user rules on
- P5 (new): load a .panda whose IC file is deleted but carried as a document copy (and separately one edited on disk after caching), then build ReferenceNetlist. If errorNets counts 'definition <path>', or the outputs differ from the engine, while filesRead holds the engine's bytes, the disk-source gap is confirmed
- P3: a throwaway census over Examples/ and Tests/ .panda files with PandaFile, listing non-default truth tables (and other semantic params) inside IC definitions at every depth. It tells which shipped checks P5.4e changes today
- P6 (new): confirm that a cache-hit nested load still records the nested file into the outer filesRead (ICLoader.cpp:152-163 records cached bytes; check the definition-records instantiation path for nested ICs whose IC::load takes the fileUnchanged branch, IC.cpp:250-263, which records nothing new but keeps m_filesRead). If a nested path can be missing from the top IC's filesRead, the reference needs each nested IC instance's own filesRead, or the limit is counted
- P4: run TestReferenceNetlist, TestReferenceSimulator and the random walks before and after, and diff. Each change traces to a fixed asymmetry or a converter defect

#### specChanges
- §2.2 Wiring (and DEVELOPER_GUIDE ~972): 'ICs are flattened into their nodes at every depth: an instance stands for the elements of the definition it was built from, each with every parameter that definition gives it; its pins are the definition's pins in pin order. An input nothing drives reads the default its element type gives that port (an IC's input: §2.13).'
- §2.13: the stale-instance rule after P2. Proposed: the definition's pins rule; a wire to a pin the definition lacks connects nothing and warns once per build (new W-number); a pin the saved instance lacked is unconnected
- §2.14: 'definitions it was built from' means the bytes the instance read. The index-path step basis is stated once P5.7d(g) is ruled (lean: the element's id in its definition)
- §4.4 first bullet: the reference flattens ICs from the definition bytes each instance was built from (recorded by the IC), parsed by its own PandaFile. Element types come from plan 3's descriptors as pure functions of (type, counts, parameters). Nothing is shared with ICLoader, Serialization or ICDefinition. Update the PandaFile paragraph (~1022-1024) to match
- Ledger: P5.4d/P5.4e notes get the chosen design; new rows for the stale-instance ruling, the descriptor refactor (plan 3 product change) and the Delays-by-place API; a P5.4f note withdrawing 'cheap'; a row for the Rx-without-Tx default discrepancy

#### codeChanges
- App/Element/ElementTypeDescriptor.h and each type: split each port's semantic attributes (defaultStatus, required) from layout. Make inputAttributes' semantic half, ParamSpec::accept and sourceLevel pure functions of (type, inputCount, outputCount, typed parameters). Element calls them, so behaviour is unchanged (P1.40-style goldens confirm)
- New Tests/Common/ReferenceRecords.{h,cpp}: RefElement (type, id, label, typed params, counts, per-input default and required; for an IC, its definition path) and RefWire. RefDefinition (records, wires, pins in pinOrder, bytes) is immutable and cached per netlist by (absolute path, bytes)
- fromScene(): the only code that reads the scene. It reads live parameters, live per-port defaults (tests' Circuit::open) and live source levels via isOn. A top-level IC carries ic->filesRead() as its byte map. It keeps an Element* to record map for the public API
- fromDefinition(bytes, path, filesRead): PandaFile parse. Each non-IC record gets typed parameters through the reference's own QVariant-to-ParamValue conversion, then the pure accept; counts checked against [min,max] and the Demux coupling; defaults and required from the pure attributes. Every refusal or mismatch is counted. A nested IC record's bytes are looked up in filesRead by resolved absolute path; a missing one is a counted limit
- ReferenceNetlist over records: Definition::workspace, CircuitBuilder, TestUtils::createWorkspace, applyPortCounts use and openPinLevel all go. Stale nested pins follow the ruled §2.13 rule with a warning list kept apart from m_errorNets
- ReferenceSimulator: a Node holds a record handle. Table/Frequency/Delay/Locked come from typed params. keyOf hashes the filesRead bytes. Delays becomes keyed by Place (top Element* plus path)
- A CTest/script check that Tests/Common/Reference*.cpp and PandaFile.cpp include no ICLoader.h, Serialization.h, ElementSerializer.h or ICDefinition.h and call no IC::load*

#### testsAndMutants
- testNestedWiredIcFlattens: a definition embedding a wired level1_d_flip_flop, or RandomCircuit's counter block, builds with zero errors and resolves across both boundaries. Must fail against the old code (qFatal, probe P1), a zero-pin IC record, and a nested pin resolved in the outer scope
- testShippedNestedCounterCounts: a shipped counter with reset counts on clean edges. Must fail against dropped nested wires and lost ~Preset/~Clear defaults
- testTruthTableInsideIcReadsItsFileTable at depth 1 and 2. Must fail against no parameter application, a key typo, and depth-1-only application
- testSameCircuitAtEveryDepth: truth table, wireless pair, rotary and switch as open pins, and a DFF with open ~Preset, run flat, depth 1 and depth 2 in lockstep. Must fail against accept skipped in the nested converter and a nested default read as Unknown
- testReferenceReadsTheBytesTheIcWasBuiltFrom: (i) a document carrying a copy of an IC file that was deleted on disk; (ii) a disk edit after caching, with no reload. The reference matches the engine. Must fail against a QFile-from-disk reader put back
- testUnreloadedDiskEditKeepsNestedState: after (ii), a rebuild keeps a nested flip-flop's stored 1. Must fail against keys hashed from disk
- testStaleNestedInstance: inner.panda with one pin more, then one fewer, after the outer saved its instance. Behaviour and warning follow the ruled §2.13 rule, and m_errorNets stays empty. Must fail against the silent-Unknown branch (ReferenceNetlist.cpp:302-303, 313-314) put back
- testRecordCountsAndParamsAreChecked: a record with an out-of-range count, a Demux with inconsistent counts, and a refused parameter are each counted. Must fail against a silent setPortSize/accept path
- Descriptor refactor: the existing element, port and serialization goldens stay byte-identical. A mutant that drops a type's defaultStatus in the pure function must fail both an app test and the reference's nested-default test
- Static no-loader check: must fail when an ICLoader.h include or an IC::loadFile call is added to ReferenceNetlist.cpp
- testNestedDelaysByPlace (with P5.7d(g)): a delay given to a nested place applies. Must fail against the Element*-keyed lookup
- testMalformedDefinitionWireIsCounted: the run continues. Must fail against restoring the qFatal
- Existing TestReferenceNetlist/TestReferenceSimulator moved to the record API, each existing mutation re-shown to fail

#### openRisks
- The descriptor refactor (C') is plan 3 product churn. If the user declines it, the fallback is the transient Element with explicit post-checks on counts and setParam returns, equal in reach but GUI-thread-bound
- filesRead completeness for nested ICs loaded through a definition's own instantiation paths is inferred from ICLoader.cpp:94-98 and 455-468 and IC.cpp:128/326. Probe P6 settles it
- Inner-place index basis (id versus record order) is coupled to P5.7d(g)'s addressing ruling. The file's record order follows stacking order (inferred, Workspace.cpp:357/519 serialize m_scene.items())
- Rx with no Tx reads Unknown (ReferenceNetlist.cpp:343-344) while §2.2 says it reads its input's default. Needs its own ledger row; with records, the Rx record's default makes the fix direct
- Embedded ICs (P5.4f) still need a PandaFile blob-registry reader and the scene IC's blob bytes (loadFromBlob records none into filesRead)

#### dependsOn
- P5.4c
- P5.4f
- P5.4g
- P5.7d(g)
- P5.8
- P5.37 (W2)
- plan 6 §2.3/§2.15 definition compiler
- plan 3 descriptor (P3.26)

### (g) Delays inside ICs in temporal mode  changed=True confidence=high ruling=True

#### finalRecommendation
Adopt O5 with the corrections the critiques found. These are corrections to how O5 is built and worded; none of them changes O5's semantics.

SPEC. In temporal mode every node takes its element's delay, including nodes inside ICs. An element inside an IC has the delay it holds in the IC's definition, so every instance of that definition, at any nesting, has the same inner delays. Sources have no delay (§2.11). Pins, junctions and Tx/Rx are aliases and cost no time (§2.2, P5.D7). An IC therefore adds no delay of its own and removes none: its inside runs in time exactly as the same circuit flattened by hand would. Before P6.2, an element's delay is zero unless a test names one; the reference keeps no type table of its own. From P6.2 the default is the descriptor's. From P7.1 the delay is the element's propagationDelay parameter, read for an inner element from its definition's record.

§2.14 WORDING. Write only "a delay is part of its element, and inside an IC part of the definition", so whatever §2.14's definition rule says applies to inner delays too. Do not add the delay-specific "starts as new" sentence the analysis proposed. Under the current rule (P5.8, and plan 6 §2.7: "the same compiled definition"), a changed inner delay restarts the IC's nodes. Plans 6 and 7 already imply that, so it confirms an existing rule rather than making a new one. Also state that a surviving node whose delay changes keeps its pending publication at the time it was scheduled for. The reference already does this (ReferenceSimulator.cpp:1300), and plan 6 §2.7 says the same.

NEW ITEM. Open a separate review item for the user: should an IC's inner nodes survive a definition edit by element-id path (top id, then nested IC element ids, then element id) when kind and ports are unchanged? That is the top-level rule applied at every scope. It would narrow P5.8 and plan 6 §2.7. If the user adopts it, the fold below goes away.

REFERENCE NOW (the stand-in, deleted at P7.1):
- Delays become circuit data. The type changes to {top-level: QHash<const Element*, qint64>; definitions: (definition file, element id in that file) -> ns}.
- The constructor and rebuild() take the delays whatever the mode, and store them. arrange() applies them in temporal mode and zeroes them in functional mode.
- setMode loses its delays argument.
- Every entry must name a computing element of a definition the circuit reads. An entry that names nothing (a pin, a missing id, a definition that is no longer read, for example after relocating the file) fails the test loudly instead of applying silently or dropping.
- keyOf folds in each read definition's EFFECTIVE inner delays, for computing nodes in file-id order, not the entries as given. A named zero and an unnamed element then hash alike, as plan 7's off-default file key would leave the bytes alike.

FILE-BACKED ONLY FOR NOW. The identity covers file-backed definitions only. Embedded definitions wait on P5.4f, nested-definition tests wait on P5.4d, and P7.1's file path waits on P5.4e.

PLAN TEXT.
- Plan 6 §2.2's "instead of from its caller" becomes: the descriptor gives the default, and the test stand-in overrides it until P7.1.
- Plan 6's core gets a test-only delay override, per top-level element and per definition element (in the compiled template), so lockstep can vary delays. Its "change a delay" walks already need this at the top level.
- Plan 7 §2.2 gains: the reference reads the parameter, and the stand-in is deleted.
- §4.3, §4.4 and §4.7 extend the random delays to the blocks' definition elements. §4.7's temporal draw puts a definition element at 0 if it is a loop member in any instance.
- The stale guide intro (DEVELOPER_GUIDE.md:903-906) is fixed in the same pass.

#### howItChanged
Compared with the corrected proposal (by place now, element type as the default):
- **Key:** the definition element, shared by every instance and nesting, not the per-instance place.
- **Default:** zero, meaning no datum, until P6.2, then the descriptor's, then the parameter's. No reference-owned type table.
- **Delays are circuit data:** setMode loses its delays argument; the constructor and rebuild keep the delays in every mode.
- **Survival:** keyOf folds in each definition's effective inner delays, not the stand-in entries as given.
- **Stand-in checks:** every entry must name a computing element of a definition the circuit reads, or the test fails.
- **§2.14 wording:** only "a delay is part of its definition", plus the rule for a pending publication when a node's delay changes. The restart is presented as what plan 6 §2.7 already implies, and survival by element-id path is raised as a separate item for the user.
- **Plan 6:** the stand-in stays as an override from P6.2 to P7.1, which needs a test-only override seam in plan 6's core and an amendment to plan 6 §2.2.
- **Deleted at P7.1:** the stand-in and the seam.
- **Embedded and nested cases:** depend on P5.4f and P5.4d.

The evidence critique's "write into block files" variant was rejected: gate records have no parameter map, and blocks are shared across a run's circuits.

#### rationale
VERIFIED STATE.
- arrange() takes each node's delay from delays.value(node.element, 0) and forces sources to 0. Its own comment says a node inside an IC has none (ReferenceSimulator.cpp:338-350).
- Delays is QHash<const Element*, qint64> (ReferenceSimulator.h:57-59).
- The constructor discards delays in functional mode (cpp:1007-1008). setMode re-arranges with whatever delays it is given (cpp:1256-1265). rebuild does the same (cpp:1267-1270).
- A surviving node keeps m_scheduled at its old time (cpp:~1300).
- keyOf hashes definitionsOf(top), the definition bytes read (cpp:165-177). loadDefinition appends those bytes "wherever the file is" (ReferenceNetlist.cpp:186-187).
- Embedded ICs are not flattened (ReferenceNetlist.cpp:158-160).
- Random circuits insert explicit zeros as delays (RandomCircuit.cpp:404-409). Blocks are written once per directory (RandomCircuit.cpp:163-167).

WHY O5 AND NOT THE CORRECTED PROPOSAL (by place, type default).
- The analysis's case holds, and all three critiques confirm it. A delay is a parameter, and every plan stores it per element of the document that holds the element:
  - plan 6 §2.2 puts it in the type's descriptor;
  - plan 6 §2.3 compiles each definition once, "kind, delay and truth table", into a node range every instance fills;
  - plan 7 §2.2 puts it in the element's propagationDelay key, and for an inner element that key is in the definition file.
- So instances share inner delays. Per-place keying admits circuits no plan can build. The spec critique verified that embedded instances share their blob too (Workspace.cpp:923-947). The evidence critique verified that SV export emits one module per definition and that MCP never reaches internalElements.
- A type default before P6.2 would be a second, reference-owned copy of plan 6's table. Zero means "no datum", which is what master's elements actually carry.
- O1 and O8 break §2.2's flattening and P5.D7's principle (a drawing must not decide timing).
- O2 and O3 lose the per-element variety the oracles already draw.
- O6 overturns P6.D5 and P7.D3/D4. It would also not work before P7.1: a gate record carries no parameter map at all (PandaFile.cpp:46-51, 331-333).
- O7 is a product feature no plan has.

CRITIQUES ADOPTED (each checked against the source):
1. Churn. Fold effective delays, not entries. Verified that the generator names zeros (RandomCircuit.cpp:404-409) and that plan 7 writes the key only off the default (P7.D4). Folding entries as given would restart an IC where plan 7 changes no bytes.
2. Churn and spec. The restart is already implied by plan 6 §2.7 plus §2.3, and by plan 7 §2.2's "keeping state by plan 6's rebuild rule". So the restart confirms existing rules. The delay-specific §2.14 sentence would lock in the coarse whole-definition survival rule. Wrapping a circuit in an IC changes rebuild behaviour for any inner edit, not only delays, so that is a §2.14 question in its own right and gets its own item.
3. Spec. The stand-in must stay as an override from P6.2 to P7.1, which contradicts plan 6 §2.2's "instead of from its caller". Plan 6's lockstep "change a delay" walks (PLAN_06 lines 253-256) need a core hook under any option that keeps per-element delays. That hook is the price of keeping the oracles strong; it is cost, named, not a reason to drop it.
4. Spec. Path keying diverges when a definition is relocated. Keying by content hash would instead diverge when the definition is edited; both are stand-in artefacts. The proper fix is to make misuse loud: every entry must resolve to a computing element of a definition actually read.
5. Spec. State how a pending publication behaves when its node's delay changes.
6. Evidence:
   - The JK that oscillated is gate-built at the top level, so it says nothing about IC insides.
   - The "7 in two circuits" baseline is not on this branch (LEDGER:183).
   - O4's rebuild con applies equally to O5, since a fold works for either key. O4 loses on domain and data model, not on rebuilds.
   - Embedded identity waits on P5.4f.
   - §4.7's temporal draw rule "loop members at 0" must reach the blocks' elements.

CRITIQUE REJECTED: the evidence critique's variant of writing propagationDelay into block files now. Gate records have no parameter map: the writer and PandaFile skip it for types with no keyed parameter (PandaFile.cpp:46-51, 331-333). Adding one is P7.1's schema change, which is O6. Also, blocks are shared across a run's circuits (RandomCircuit.cpp:163-167), so per-circuit inner delays cannot live in them.

COST.
- In the app, none beyond plan 6's compiled template, plus a test-only override seam in plan 6's core.
- The real cost is temporal mode doing its job: inner gate-built loops become timed, which adds instants and can make them oscillate. Measure it, do not avoid it.

#### rejectedOptions
- {"option": "O1 no delay inside ICs (as built)", "why": "Wrapping a circuit in an IC changes its timing, which contradicts \u00a72.2's flattening and P5.D7's principle. It also hides oscillation inside components from plan 7 \u00a72.7's examples test"}
- {"option": "O2 delays by type only", "why": "Drops the per-element variety the random circuits already draw (RandomCircuit.cpp:404-409), and cannot express plan 7's parameter"}
- {"option": "O3 type inside ICs, per element at top level (review's first proposal)", "why": "Different rules inside and outside ICs. Needs a reference-owned copy of plan 6's type table before P6.2. Its later step inherits O4's per-place defects"}
- {"option": "O4 by place with type default (corrected proposal)", "why": "A place identifies an instance's state, while a delay is a definition element's parameter (plan 6 \u00a72.3, plan 7 \u00a72.2). Per-place keying admits circuits no plan, editor, MCP or SV export can build, and the type default duplicates plan 6's table"}
- {"option": "O6 bring P6.2/P7.1 forward", "why": "Overturns P6.D5 and P7.D3/D4 for the same semantics as O5. Better test fidelity is the only gain, and O5's loud-entry check plus the effective-delay fold close most of that gap"}
- {"option": "O7 definition delays plus per-instance overrides", "why": "A new product feature with no UI, file format or plan"}
- {"option": "O8 black-box IC delay at its pins", "why": "Contradicts P5.D7 and \u00a72.2; inner loops stay zero-delay"}
- {"option": "Evidence critique's variant: inner delays in block files now", "why": "Not expressible before P7.1's schema change (gate records have no parameter map), and block files are shared across circuits"}

#### critiquesAdopted
- churn: fold each read definition's effective per-node delays (computing nodes, file-id order) into keyOf, not the stand-in entries as given; test that naming an inner delay at its effective value keeps the IC's nodes
- churn/spec: the inner-delay restart is already implied by plan 6 §2.7 + §2.3 and plan 7 §2.2; present it as a confirmation, and write only 'an inner delay is part of its definition' into §2.14
- churn: open a separate review item on inner-node survival by element-id path at every scope (would narrow P5.8 and plan 6 §2.7; user ruling)
- spec: the stand-in stays as an override P6.2..P7.1; amend plan 6 §2.2's 'instead of from its caller'; plan 6's core gets a test-only delay override per top-level element and per definition element in the compiled template for lockstep
- spec: path-keyed stand-in diverges on relocation; resolved by requiring every entry to name a computing element of a definition the circuit reads (fail loudly otherwise)
- spec: §2.14 states that a surviving node whose delay changes keeps its pending publication at its scheduled time (cpp:~1300; plan 6 §2.7)
- spec/evidence: O4's §2.14 con is not distinguishing (a fold works for any key); O4 loses on domain and data model
- spec/evidence: embedded definitions not flattened (ReferenceNetlist.cpp:158-160); embedded identity waits on P5.4f, nested test on P5.4d
- evidence: drop the JK oscillation as IC evidence (gate-built at top level)
- evidence: probe 2's '7 in two circuits' baseline must be re-established on this branch (LEDGER:183)
- evidence: §4.7's temporal draw rule 'loop members at 0' extends to definition elements (0 if a loop member in any instance)
- evidence: rebuild() keeps taking the stand-in in every mode; only setMode loses the argument

#### critiquesRejected
- evidence: write inner delays into block files under propagationDelay now. Rejected: gate records carry no parameter map before a logic type has a keyed parameter (PandaFile.cpp:46-51, 331-333), so it needs P7.1's schema change (O6, overturning P6.D5/P7.D3); and blocks are written once per directory and shared by every circuit of a run (RandomCircuit.cpp:163-167), so per-circuit inner delays cannot live there
- churn (partial): that the survival-by-id-path rule should be presumed most proper. Not ruled here; it is a §2.14 question in its own right, raised as its own item. Until it is ruled, the fold implements the existing rule

#### rulingsTouched
- Review item (g) recommendation (REVIEW_05_reference_rounds.md:347-359, 463), by type now and by place later: replaced; user ruling needed
- Corrected proposal (by place now, type default): replaced; user ruling needed
- §2.14 / P5.8 and plan 6 §2.7 (inner nodes survive only with the same definitions): kept and confirmed for inner delays, with no delay-specific sentence. A NEW item proposes survival by element-id path at every scope, which would narrow them; user ruling needed
- P5.D7 (aliases and IC pins cost no time): supported; its principle extends to inner nodes
- P6.D5 (each type's delay in the descriptor): kept. Plan 6 §2.2's 'instead of from its caller' text is amended (stand-in as override until P7.1), and plan 6's core gains a test-only override seam; the user should be told
- P7.D3/P7.D4 (the parameter and off-default key in plan 7): kept; plan 7 also deletes the stand-in and the seam
- P5.D1 (functional mode = every delay zero): unchanged
- P5.4d, P5.4e, P5.4f: become prerequisites of the nested, P7.1-path and embedded parts
- §4.4's 'delay from its caller, since master's elements carry none': rewritten

#### probesNeeded
- Shipped components with inner delays. With O5 built, run the 73 IC components, the six fixtures and the 21 examples in temporal mode at plan 6 §2.2's type delays, inner elements included; settle each step with a large budget. Measure: trips, budget stops, settles still due (oscillation), and outputs that differ from functional mode. No oscillation: O5 adds only lag. Some oscillate: real behaviour that O1 hid, and each case needs a ruling (fix the construction, the values, or document it). Use relwithdebinfo, one case per core
- Exact oracle with delays (P5.13) on draws with blocks carrying per-definition-element delays. FIRST re-establish the baseline unsound count on this branch, because b28bb61ad is not an ancestor (LEDGER:183). No new unsound outputs: the rules hold inside ICs. New ones: a gap in §2.10/§2.8 that must be fixed before plan 7
- §4.7 delayed draw: count the blocks whose inner loops feed memory other than through a delayed Or. None: the premise holds. Some: §4.7 excludes them or names their exposures
- Fold check: rebuild after adding a 0 entry for an unnamed inner element. Restart under an entries-as-given fold and none under the effective fold confirms that correction 1 is needed
- Plan 6 cost: callgrind instruction counts of temporal ticks on the multi-cycle CPU and the 8-bit stack pointer, inner delays at type values against zero. Over budget is recorded as the cost of a correct temporal mode, not a reason to change the semantics

#### specChanges
- Plan §2.1 / guide: 'In temporal mode every node has its element's delay, a node inside an IC included: the delay its element has in the IC's definition, shared by every instance and nesting of it. Sources have none (§2.11), and aliases cost no time (§2.2).'
- Plan §2.2 / guide Wiring: ICs are flattened into their nodes, each keeping its delay, so an IC's inside runs in time as the same circuit flattened by hand
- Plan §2.10: the delay and tie rules apply in every scope; a loop inside an IC through delayed nodes runs in time
- Plan §2.13: an IC adds no delay and removes none
- Plan §2.14: 'A delay is part of its element, and inside an IC part of its definition' (so the definition rule applies, with no delay-specific sentence). 'A surviving node whose delay changes keeps its pending publication at its scheduled time.'
- New review item: should inner nodes survive a definition edit by element-id path at every scope? Would narrow P5.8 / plan 6 §2.7; needs a user ruling
- Plan §4.4: delays come from the circuit: the test stand-in now (top-level elements; definition file plus element id), zero where none is named; the descriptor's default from P6.2 with the stand-in as override; the parameter from P7.1, after which the stand-in is deleted. Add the Time tests listed below
- Plan §4.3: random delays (0 or 1 to 30 ns) also drawn per definition element of the building blocks; the walks' 'change a delay' edit includes them
- Plan §4.7: the temporal and delayed draws assign delays per definition element; a definition element is at 0 if it is a loop member in any instance; state how the delayed draw treats blocks whose inner loops feed memory directly (probe 3)
- Plan 6 §2.2: replace 'instead of from its caller' with: the default from the descriptor, with plan 5's test stand-in overriding it until plan 7. Plan 6's core gains a test-only delay override per top-level element and per definition element (in the compiled template), used by lockstep. Add 'a delay inside a (nested) IC' to the builder's tests (plan 6 line 150 covers only tables)
- Plan 7 §2.2: the reference reads propagationDelay from elements and, for inner elements, from definition records through P5.4e's path; the stand-in and plan 6's override hook are deleted
- Ledger: P5.4d, P5.4e and P5.4f become prerequisites of O5's nested, P7.1 and embedded cases
- DEVELOPER_GUIDE.md:903-906: fix the stale intro that says delays, rounds and rebuilds are not built yet

#### codeChanges
- Tests/Common/ReferenceNetlist.{h,cpp}: expose each flattened element's innermost definition file (m_icFiles of its scope's instance; empty at the top level), and each read definition's computing elements in file-id order. The file id is kept (ReferenceNetlist.cpp:215; Scene.cpp:142-147)
- Tests/Common/ReferenceSimulator.h:57-59: Delays becomes a struct { QHash<const Element*, qint64> elements; QHash<QString /*definition file*/, QHash<int /*element id*/, qint64>> definitions; }, documented as the stand-in for the element's own delay until P7.1. Rewrite the class doc (h:39-41)
- ReferenceSimulator.cpp readCircuit/arrange (338-359, 411-503): each node gets ownDelay (top level by Element*, inner by (definition, id), sources 0). arrange applies ownDelay in temporal mode and zero in functional mode. Delete the 'Question for the plan' at 348-350. Fail (qFatal or a recorded error the tests assert on) for an entry that does not name a computing element of a definition the circuit reads
- keyOf (cpp:165-177): append to the hashed definition bytes each read definition's effective inner delays (computing nodes, file-id order), not the entries as given
- Constructor (cpp:1007-1008) and rebuild (1267-1270) store the delays in every mode; setMode (h:147, cpp:1256-1265) drops its delays argument and re-arranges from the stored delays
- Tests/Common/RandomCircuit.{h,cpp}: draw delays per building block's definition elements into definitions (0 at loop members in any instance for the temporal draw), add a feature counter, print them in describeRandomCircuit
- Plan 6 (P6.2): the default becomes the descriptor's; the core gets a test-only override seam. Plan 7 (P7.1): read the parameter; delete the stand-in and the seam

#### testsAndMutants
- testAnICsInsideRunsAtItsElementsDelays: an IC (a Not into an And, plus a D flip-flop with a delayed data path) against the same circuit flattened by hand, at the same per-definition-element delays; a temporal walk must match at every instant. Mutant: inner delays forced to 0 (the as-built lookup by inner Element*)
- testInstancesShareTheirDefinitionsDelays: two instances, one entry for the definition element; both move at t+d. Mutant: lookup by place or by top-level element
- testANestedDefinitionsDelayAppliesWhereverItIsNested (after P5.4d): mutant keys by the outermost definition
- testADelayChangedInADefinitionRestartsTheICsNodes (current §2.14 rule): an inner D flip-flop at Q=1; an unchanged delay keeps Q=1, a changed one starts fresh. Mutant: no fold into keyOf. If the user rules id-path survival, this test flips to 'keeps Q'
- testNamingAnInnerDelayAtItsEffectiveValueKeepsTheICsNodes: add an entry of 0 for an unnamed element; the IC's nodes survive. Mutant: fold the entries as given (the churn critique's defect)
- testAStandInEntryNamingNoComputingElementFails: an entry for a pin id, a missing id, or a definition that is not read is reported. Mutant: silently ignore it
- testASurvivingNodesDelayChangeKeepsItsPendingPublication: a delayed And with a publication pending; a rebuild changes its delay; the publication lands at the old t+d. Mutant: reschedule at the new delay or drop it
- testARingInsideAnICOscillatesInTemporalMode: a Nand-enabled ring of Nots inside an IC oscillates at nonzero inner delays and reads Unknown in functional mode. Mutant: inner delays 0
- testModeSwitchKeepsEveryValue (TestReferenceSimulator.cpp:2271-2310) rewritten: construct functional with delays, switch to temporal (no argument) and the delays apply; switch back and every delay is zero. Mutants: setMode keeps the previous arrangement; the constructor drops the delays in functional mode
- TestRandomCircuit::testEveryFeatureIsGenerated gains 'delayed definition elements > 0'. Mutant: never draw inner delays
- Each new check is broken on purpose once and must fail (CLAUDE.md rule)

#### openRisks
- Probe 1 may show gate-built components oscillating or settling differently with inner delays. That is correct behaviour O1 hid, but it can fail plan 7 §2.7's examples test and needs per-case rulings
- The stand-in remains an imitation of plan 7's data path until P7.1. Relocating or rewriting a definition in a test is made loud rather than faithful
- Plan 6 needs a test-only override seam in the core for lockstep; small, but it is code no user path reaches until plan 7
- If the user rules id-path survival in the new item, the keyOf fold and its restart test flip, and plan 6 §2.7 changes
- Embedded definitions stay outside O5's tests until P5.4f is ruled
- Timed inner loops add temporal instants: an unmeasured running cost on IC-heavy circuits

#### dependsOn
- (h) surviving clock whose delay a rebuild changes, for consistency of the pending-publication wording
- new item: inner-node survival granularity on a definition edit (§2.14 / P5.8 / plan 6 §2.7)
- P5.4d nested IC qFatal
- P5.4e file parameters through descriptor keys
- P5.4f embedded ICs in the reference
- P5.3e temporal walks
- P5.13 exact oracle with delays
- P6.2
- P7.1

### item 5: Publications still due when the round budget stops an instant  changed=True confidence=medium ruling=True

#### finalRecommendation
When the round budget is reached, suspend the instant and resume the same instant later. Do not hand its leftover publications to the next instant. Two changes go beyond the analysis's R+H: what triggers the suspension, and the shape and size of the cap that falls back.

1. What happens at a cut. This is the analysis's core and it stays. An instant cut mid-rounds is the same instant, suspended with every piece of its state:
   - values;
   - the divergent and covering marks of every slot, not only of the publications still due;
   - memory (stored, last, fresh);
   - the publications due, with their pulse, cause and marks;
   - the scheduled publications;
   - the full trip history (each round-start state and its hash);
   - the cumulative round count and the instant's own time.

   The tick stops there and simulated time is held. The next tick resumes the instant first, at its own time, and nothing joins it: untimed changes, due edges and timed changes each run after it ends, at their times. Until it ends, observers see the state after the last instant that ended, so nothing shown is invented (§2.12). A copy carries the suspension. On resume, the trip check runs on the suspended state first.

2. What triggers the cut. This is new, adopted from the spec critique. The trigger is §2.12's existing wall-time deadline, checked between rounds as well as between instants. It is not a fixed 1,000-round count written into the spec. Once a cut never changes a result, a round count is a second pacing mechanism and has no semantic role. A fixed count would also make clocks run slow by design on any full-ripple chain longer than the budget (P5.D12's basis treats a slow clock as a defect), even on a machine that could keep up. The 1,000 stays only as an injectable, deterministic stand-in for the deadline: the reference uses it in its suspend-equals-whole tests, and plan 6 uses it in per-tick lockstep. The reference with no stand-in runs each instant to its end.

3. Settles. A settle counts only instants that end; a resumption is not an instant. So a settle never depends on where cuts fall. (Adopted from the churn and spec critiques.)

4. Edits during a suspension. A rebuild or mode switch takes effect at the first instant after the suspended instant ends. It is deferred, and the suspended instant keeps resuming under the deadline. It is not finished synchronously. Both give identical results; the deferred form keeps the single deadline guarantee. Item (b)'s analogy with "the budget's in-flight publications" is rewritten.

5. The cap that changes a result. This is H, revised from the analysis's fixed H.
   - Size: H_eff = max(H0, k·M + c), where M is the number of memory nodes and k and c are set by probe. It must be large enough that every instant with no memory feedback, and every single ring, ends exactly at any circuit size. A fixed constant cannot guarantee that, and would repeat option C's flaw at scale.
   - Assertion: the reference asserts that an instant whose publishers form no memory cycle never reaches H_eff.
   - Fallback: past H_eff, every memory node that published in the instant stores Unknown. That Unknown moves at will until the instant ends, a pulse every reader takes in every later round (a new per-slot mark). Any memory node that publishes after the fallback does the same. Each memory node then publishes at most once after the fallback, so the instant provably ends within about M more rounds; the analysis's "then ends as normal" was not shown. It is counted and warned.
   - Why not a trip's plain Unknown: readers that have not been reached yet would hold a level (§2.3).

The as-built defects are recorded whatever the ruling:
- lost or demoted pulses and dropped mark-turn publications (withoutPulses(pending, false));
- divergent marks of slots that already landed, cleared at the cut (unsound through steady divergent gate inputs);
- later instants of the same tick reading stale slots;
- a second cut overwriting the first remnant;
- the temporal remnant landing at the next window's start;
- the trip history restarting each instant (long rings never trip).

User rulings needed:
- P5.D9: its "a budget of 1,000 rounds with its own warning" becomes a test stand-in, and H_eff's fallback narrows "an instant trips only when its rounds repeat a state".
- Review item 6: which warning H's fallback gives.
- §2.12: the deadline is extended to between rounds.
- Review item 5's proposed "carry them over as plain values" is replaced.

#### howItChanged
Against the corrected proposal, the resume-first core is kept. It is made precise:
- the trip history, the marks of every slot, memory's last and fresh state, the scheduled publications, the round count and the instant's time are all carried;
- it is the same instant, and nothing joins it;
- the tick stops at the cut and time is held;
- observers see the state from before the instant.

Against the analysis's R+H:
- The trigger is the §2.12 wall-time deadline checked between rounds; the fixed 1,000 is only a test stand-in (spec critique).
- Settles count only instants that end (churn and spec critiques).
- Edits during a suspension are deferred until the instant ends, not finished synchronously (churn critique).
- H is not a fixed constant but scales with the memory count, max(H0, k·M + c), with an acyclic-bound assertion (churn and spec critiques).
- H's fallback Unknown moves at will until the instant ends, and so does memory that publishes after it, which makes termination provable (my own, prompted by the termination gap the spec and evidence critiques found).
- The proposal's divergent-mark concern is restored as an unsound path, through steady divergent gate inputs (evidence critique), with probe P4b.
- The trip check runs first on resume.
- The trip-history memory cost is named, with a bounded-memory exact detector for plan 6.
- §2.9's "a budget set too small shows in the suite" moves to H_eff.

#### rationale
This rests on code I read myself.

**1. The as-built cut (verified).** At ReferenceSimulator.cpp:1484-1490 the cut assigns m_inFlight = withoutPulses(pending, false) and leaves the loop. withoutPulses (1677-1692) clears pulse and divergent, and drops any publication that leaves its slot's value unchanged. So pulse-only and mark-turn publications vanish, and pulses that change their slot become single events. After the loop, m_divergent.fill(false) (1510-1511) clears every slot's mark, including slots that landed before the cut.

**2. The evidence critique is right, and the analysis was wrong to narrow the proposal's concern to pulses (verified).** In gate evaluation, an input that reads divergent now and was divergent before goes into `steady` (1734-1735). It joins `moving` whenever the gate has an event (1739-1741), and a gate pulses when those levels change its output (1806-1812). So clearing the marks at the cut can turn "Xor pulses, the flip-flop it clocks stores Unknown" into "Xor does not pulse, the flip-flop holds", a known level where the spec gives Unknown. The covering rule does not rescue this case, because it requires isLevel(state.last.at(1)) (1876-1877). The shipped test testDivergentUnknownIsOneLevelPerOrderInLaterRounds (TestReferenceSimulator.cpp:1322-1330, comment) already pins the two behaviours: later rounds of the same instant versus the next instant. So the corrected proposal's concern holds as stated, and the suspension must carry every slot's mark. The analysis's own code change (no fill at the cut) already does that; its argument was what was wrong.

**3. Tick-level defects (verified).**
- tickTo's loops (1200-1202, 1215-1217) use nextDue and dueAt (1128-1188), which never look at m_inFlight. So later edges in the same tick run on stale slots.
- 1489 assigns m_inFlight, and only runSeeds consumes it (1106), so a second cut in a tick overwrites the first remnant.
- m_time = time (1203, 1218), and runSeeds runs at m_time (1113), so a temporal remnant lands at the next window's start.
- The trip history is local to runRounds (1435-1440), so a ring whose period exceeds the budget never trips.

These make option A unsound and A' insufficient. Only continuing the same instant reproduces the unbounded spec. That is §2.12's principle ("what remains runs later, in the same order, and nothing a tick shows is invented", PLAN lines 296-298) applied to rounds.

**4. Why the deadline, not a round count, triggers the suspension (spec critique adopted).**
- Under suspension a cut changes no result, so its position is purely a pacing matter.
- §2.12 already has exactly one pacing rule, a wall-time deadline between instants. The reference does not model it (grep finds no "deadline" in ReferenceSimulator.{h,cpp}), so per-tick lockstep must already inject or disable it.
- The analysis rejected W because "cut points depend on machine speed". The same is true of the shipped deadline, so that objection is inconsistent.
- A fixed 1,000-round suspension that holds time makes a 1 kHz clock driving a 1,001-latch chain fall further and further behind on any machine. P5.D12's basis calls a clock that runs slow a defect (PLAN line ~1420).
- So the fixed count becomes a deterministic test stand-in. P5.22 pins H_eff, not the 1,000.
- This needs a ruling because P5.D9 (PLAN line 1405) names "a budget of 1,000 rounds with its own warning".

**5. H.** The churn and spec critiques both show that a fixed constant cannot make "every acyclic chain and single ring finishes exactly" true: chain length is bounded only by circuit size. So H_eff scales with the memory count and is backed by an assertion. That the bound holds is inferred (from §2.5: a memory node publishes after the round, so depth bounds rounds when there is no feedback) and must be confirmed by probe.

The analysis's fallback (pulse once, then "ends as normal") is not shown to terminate. After a trip, rounds continue (1497-1503), and memory at Unknown with a moving input republishes pulses (2006-2012). Two critiques say so.

I strengthen the fallback to an Unknown that moves at will until the instant ends (§2.8 already says a pulse "moves at will at every step, after the last event too"):
- Termination follows: each memory node publishes at most once after the fallback.
- Soundness: an Unknown free for the rest of the instant over-approximates any finite remainder. A once-only pulse would not, because a reader woken later by another input would no longer see it move.
- Both points are inferred and need probes P11 and P15.

A per-feedback-component trip criterion was considered and rejected. It ends the ring with a plain Unknown, and the downstream counter then holds a level where the whole-state spec gives Unknown (§2.3). The churn and evidence critiques agree.

**6. Running costs, named.**
- A clock read per round, or every few rounds. Small.
- The trip history kept across ticks, up to H_eff rounds. The reference stores a full RoundState per round and scans the hashes linearly (1441-1504), which is O(H·state) memory and O(H²) comparisons. Plan 6 needs exact first-repeat detection with bounded cost: an incremental (Zobrist) hash over the slots each round changes, a hash set, and a per-round delta log to rebuild a candidate's state and verify it. That costs memory proportional to the publications made, not to H times the state. Brent or Floyd cycle detection is rejected because it finds a later repeat, which changes the trip round and the set of cycled nodes (evidence critique).
- The before-state display. Free if plan 6 syncs only at the end of a tick and skips the sync while an instant is suspended. Otherwise an undo log of the instant's changes (inferred).
- Deferred edits. Plan 6 must decouple the engine's topology from live Element pointers. The reference already holds topology by shared_ptr and keys nodes (1268-1276).
- Lag. Simulated time falls behind wall time only when the machine cannot run the rounds due, as §2.12 already accepts between instants.

**7. Corrected citation (evidence critique).** setMode's comment "lands at its time" (1254-1258) is about pending delayed publications. m_inFlight survives a mode switch only because setMode never touches it.

#### rejectedOptions
- {"option": "A. As built: the remnant lands at the next instant as plain values", "why": "Unsound in four ways: lost or demoted pulses and dropped mark-turn publications (withoutPulses at 1677-1692); landed slots' divergent marks cleared at the cut (1511, read through steady gate inputs at 1734-1741); stale reads by later instants of the same tick (1200-1202, 1215-1217); a second cut's overwrite (1489). The temporal remnant also lands at the wrong time (1203), and long rings never trip (1435-1440). Review item 5's analogy with a delayed publication is false: a delay swallows a pulse, and a remnant has no delay."}
- {"option": "A'. As built with its defects patched, history restarting", "why": "Rings longer than the budget still never trip, and the trip phase depends on the cut; marks and pulses would cross a boundary \u00a72.8 forbids."}
- {"option": "B. Drop the remnant", "why": "Slots disagree with stored state; the review already calls it wrong."}
- {"option": "C. Unknown at the budget", "why": "The budget would change results of finite chains; a plain Unknown is unsound for readers not reached yet (\u00a72.3)."}
- {"option": "N. No cap at all", "why": "A ring driving a wide counter does not repeat a whole state in practice, so time and edits stall forever."}
- {"option": "R+H with a fixed 1,000-round suspension trigger (the analysis)", "why": "A second pacing mechanism beside \u00a72.12's deadline, with no semantic role once cuts never change results. It makes clocks run slow by design on full-ripple chains longer than the budget, even on machines that could keep up."}
- {"option": "R+H with a fixed constant H", "why": "Cannot keep every acyclic chain exact; at scale H it repeats option C's flaw."}
- {"option": "H's fallback as a one-round pulse, then 'ends as normal'", "why": "Termination is not shown, and a reader woken later by another input no longer sees the pulse move, so it can hold where the unbounded run gives Unknown (inferred)."}
- {"option": "Settle counts each resumption as an instant", "why": "Makes where a settle stops depend on where cuts fall, contradicting 'cuts never change a result'."}
- {"option": "Finish a suspended instant synchronously on a rebuild or mode switch", "why": "Same results as deferring, but stalls the UI for up to H_eff rounds and breaks the single deadline guarantee."}
- {"option": "Trip on the state of each feedback component instead of the whole state", "why": "The ring ends with a plain Unknown while a downstream counter holds a known count where the whole-state spec gives Unknown (\u00a72.3); also overturns P5.D9 more broadly."}
- {"option": "Brent or Floyd cycle detection to bound the history's memory", "why": "Finds a later repeat than the first, so the trip round and the set of cycled nodes change."}

#### critiquesAdopted
- evidence: clearing m_divergent at the cut (ReferenceSimulator.cpp:1511) clears marks of slots that already landed. Gates read steady divergent inputs at their levels when they have an event (1734-1741, 1806-1812), and the covering rule needs the clock's last value to be a level (1876-1877), so losing marks is unsound, not only pessimistic. The proposal's concern stands as stated; add P4b and a test.
- evidence: the cost of the trip history across a suspension is O(H x full RoundState) memory plus quadratic hash scans (1441-1504), not 'near zero'. Name it and give plan 6 a bounded-memory exact first-repeat detector. Floyd and Brent are rejected because they move the trip round.
- evidence + spec: nothing shows that the instant ends after H's fallback (rounds continue after a trip, 1497-1503; Unknown memory republishes pulses, 2006-2012). Fixed by an Unknown that moves at will until the instant ends, which makes termination provable, plus a probe.
- evidence: P11 must also run in temporal mode with delayed readers (scheduled values are left as they are at the fallback).
- evidence: the budget check precedes the trip check (1484 before 1493), so a resume must run the trip check on the suspended state first; pin it in P5.22.
- evidence: the setMode citation is corrected (the comment at 1254-1258 is about m_scheduled).
- evidence: the reference has no deadline, so R would be the first mid-tick stop it models; this is precision, and the code changes cover it.
- spec: use the §2.12 wall-time deadline between rounds as the suspension trigger; the analysis's W rejection is inconsistent with the deadline the spec already has. The fixed 1,000 becomes a deterministic test stand-in; P5.22 pins H_eff.
- spec: a fixed-round suspension makes clocks run slow by design on full-ripple chains longer than the budget (P5.D12's basis calls that a defect).
- spec + churn: a settle counts instants that end, not resumptions.
- spec: §2.9's 'a budget set too small shows in the suite' moves to H_eff.
- spec + churn: a fixed H cannot keep every acyclic chain exact (option C's flaw at scale); make it structural with an assertion.
- churn: defer edits and mode switches until the suspended instant ends instead of a synchronous finish of up to H rounds; same results, and the deadline guarantee is kept.
- churn: name the wall-time lag as a cost (under the deadline trigger it occurs only when the machine cannot keep up).
- churn: termination framing. Whole-state repeats over a finite state space are guaranteed but can take exponentially many rounds; state exactly which circuits H_eff cuts (reachable state beyond H_eff), and record that a per-component trip criterion was considered and rejected.

#### critiquesRejected
- churn: gate H's fallback on a separate 'publications followed a feedback cycle' detector at run time. Partly rejected: H_eff = max(H0, k·M + c) plus an assertion that an instant without a memory cycle never reaches it gives the same guarantee with a static count. A run-time cycle detector is redundant if the acyclic bound holds, and the assertion shows it if it does not.
- evidence: 'None better' than R+H. Rejected: the spec critique's deadline trigger, the structural H, the settle counting and the termination gap each change the design, so R+H as written is not the most proper.
- spec: the reference needs no suspension machinery at all. Narrowed: the reference keeps an injectable cut (the stand-in) so its own tests show resume-equals-whole and pin the before-state display, nothing joining the instant, the trip check on resume and deferred edits. The default (no cut) runs each instant to its end or to H_eff.

#### rulingsTouched
- Review item 5 (proposed 'carry them over as plain values', not ruled): replaced by suspending and resuming the same instant.
- P5.D9 (user ruling 2026-10-16): 'a budget of 1,000 rounds with its own warning' stops being a spec rule and becomes a deterministic test stand-in for the deadline. H_eff's fallback narrows 'an instant trips only when its rounds repeat a state'. USER RULING NEEDED.
- §2.12 / P5.D12: the wall-time deadline is checked between rounds as well as between instants; a settle counts only instants that end; an edit made during a suspension takes effect at the first instant after it. Extension; USER RULING NEEDED as part of the P5.D9 ruling.
- Review item 6 (warned once): the budget warning loses its meaning; H_eff's fallback needs a warning (its own, or the oscillation warning). USER RULING NEEDED on which.
- Review item 7 (a trip's Unknown is plain): stands for trips. H_eff's fallback deliberately uses an Unknown that moves at will until the instant ends; state why it differs.
- Review item (b): its analogy with 'the budget's in-flight publications' and its last sentence are rewritten; a mode switch during a suspension is deferred until the instant ends.
- §2.14 snapshots: a copy carries a suspended instant with all its state.
- P5.22: pins H_eff at H_eff-1, H_eff and H_eff+1, and the order of the trip check on resume; the 1,000 is not pinned as a spec cap.
- P5.24-style provisional value: H0, k and c are provisional, measured by P10, P14 and P15 and timed in plan 6.
- §8 risk row (rings of more than 500 memory nodes): they trip exactly across ticks under the deadline; H_eff bounds what cannot end.

#### probesNeeded
- P1-P9 as in the analysis, run against an unbounded scratch build (kRoundBudget very large) versus as-built. Outcome A of each confirms the named as-built defect; outcome B withdraws that specific claim.
- P4b (evidence critique): testDivergentUnknownIsOneLevelPerOrderInLaterRounds with x's flip-flop chain lengthened to about 1,000 stages so x rises in the first round after the cut. Unbounded gives the flip-flop Unknown and as-built makes it hold: losing landed slots' marks is unsound, so carry m_divergent for every slot. Both give Unknown: re-read 1734-1741.
- P10: a 3-latch ring with a Not clocking a 40-bit T ripple counter, budget at 100,000 in a scratch build. No trip, counter advancing: H_eff is required. Early trip: look for a non-ending construction or argue that instants end in bounded rounds.
- P11 (extended): on random feedback circuits and the P8/P10 shapes, compare a small injected H_eff with unbounded runs that end, in functional mode and in temporal mode with delayed readers, slot by slot including scheduled values and times. Every slot equal or Unknown: sound. Any differing level: the fallback is unsound, fix it before ruling. Run the analysis's one-round-pulse fallback and the moves-at-will-until-the-end fallback side by side to see whether the one-round form is actually unsound.
- P13 (lag): a 1,001-latch chain on a 1 kHz functional clock, 100 ticks of 1 ms each, under a fixed-1,000-round suspension versus a deadline-triggered one. Growing edge backlog under the fixed count and none under the deadline (on a machine that keeps up) confirms the spec critique's trigger argument.
- P14 (acyclic bound): in the reference, assert that an instant whose publishers form no memory cycle ends within M + c rounds, and run it over the random walks and every fixture. The assertion never fires: set k and c. It fires: derive the bound from the longest path in the memory graph before ruling.
- P15 (termination after the fallback): on P8/P10 shapes with a small H_eff, count rounds after the fallback. At most M + c with the moves-at-will fallback confirms the termination argument; more names a publisher the argument misses.
- P12: the budget-independence sweep on the implemented design, with injected cuts at 1, 2, 3, 7 and 1,000 rounds, plus edits made during suspensions, comparing every observed value after each instant ends. Identical: cuts only delay. A difference names a missing state component or a deferral bug.

#### specChanges
- §2.9: replace 'A budget of 1,000 rounds stops an instant, with a warning of its own' with: an instant the deadline cuts between rounds is suspended with its whole state (values, every slot's divergent and covering marks, memory, the publications due with pulse, cause and marks, the pending delayed publications, the round-start states it has seen, its round count and its time) and resumed first at its time with nothing joining it, so a cut never changes a result. Extend 'a trip never makes memory sample a cone that has not settled' to cuts.
- §2.9: add the instant limit H_eff = max(H0, k·M + c) (provisional values). Past it, every memory node that published in the instant stores Unknown that moves at will until the instant ends, and so does any memory node that publishes after it; counted and warned. Say why it is not a trip's plain Unknown, and that the instant then ends within about M rounds. State that an instant without memory feedback never reaches it.
- §2.9 last bullet: 'a budget set too small shows in the suite' becomes about H_eff.
- §2.12: the deadline is checked between rounds too; while an instant is suspended the outputs show the state after the last instant that ended; a settle counts instants that end; an edit or mode switch made during a suspension takes effect at the first instant after it ends.
- §2.8: a delayed publication still lands as a plain value; nothing else crosses an instant's end, and a suspension is not an instant's end.
- §2.14: a snapshot carries a suspended instant with all its state; a rebuild or mode switch during one is deferred.
- §3.8: replace the as-built bullet with the findings (lost or demoted pulses, cleared landed marks, stale reads, overwrite, temporal time shift, long-ring artifact) and probes P1-P15.
- §4.4 hand-test list, §6 (a new decision for the cut semantics and P5.D9's amended text once ruled), §7 (H0, k and c provisional; whether instants end outside H_eff), §8 risk row: updated accordingly.
- DEVELOPER_GUIDE.md 'Trips and the Budget', 'Ticks and Settles' and 'Rebuilds, Mode Switches and Snapshots': the same changes.
- REVIEW_05_reference_rounds.md: item 5 and its table row; item (b)'s analogy.

#### codeChanges
- ReferenceSimulator.h: replace m_inFlight with std::optional<Suspended> m_suspended (time, pending with every flag, the round-start states and their hashes, round count, deferred rebuild or mode request). Make the cut an injectable round count (default: none). Add H_eff computed per rebuild from M, a per-slot 'moves at will until the instant ends' mark, and counters for suspensions and fallbacks.
- ReferenceSimulator.cpp runRounds: split into begin and resume. At an injected cut, store the state and return without m_divergent.fill(false) and without withoutPulses(pending, false). On resume, run the trip check on the suspended state first. Replace the linear hash scan (1496) with a hash map. Assert that an instant whose publishers form no memory cycle stays under H_eff. Implement the fallback with the new mark, which readingOf reads as a pulse in every round until the instant ends.
- tickTo (both modes): resume first; while still suspended, return without moving m_time, seeding, or running due instants. settle: a resumption is not counted as an instant. seedsDue includes the suspension.
- observed() and output(): show the state after the last instant that ended while one is suspended (the reference may keep a copy taken at the instant's start).
- rebuild and setMode: if an instant is suspended, record the request and apply it at the first instant after the suspended one ends; remove follow(m_inFlight).
- RandomCircuit.cpp: add a reader of the ripple chain's last stage on the chain's clock, and occasionally a zero-delay latch ring longer than half the stand-in cut, so the walks exercise stale reads and long-ring trips.
- Plan 6 core (P5.30b6): suspend and resume identically under the wall-time deadline checked between rounds (or every few rounds); exact first-repeat detection with an incremental (Zobrist) hash, a hash set and a per-round delta log; skip the display sync while suspended; defer rebuilds and mode switches, with the engine's topology decoupled from live Element pointers; enforce H_eff; time the worst cases.

#### testsAndMutants
- testRoundBudgetStopsAnInstantWithItsPublicationsInFlight becomes testCutSuspendsAnInstant: with the cut injected at 1,000 rounds, 1,000 stages suspend and every stage shows the state from before; the next tick shows all high, with cumulative rounds 1,001. Mutants: observed() reads live values; the instant merged with seeds.
- testCutNeverChangesAResult: the P1, P4b, P5, P6, P7 and P8 circuits with cuts at 1, 2, 3, 7 and 1,000 rounds must equal the uncut run. Mutants: the as-built withoutPulses landing, history reset on resume, marks cleared at the cut, later instants run before the resume, a remnant assigned rather than carried. Each must fail for at least one cut.
- testCutKeepsAPulse (P1), testCutKeepsAPulseThatChangesItsSlot (P2), testCutKeepsAMarkTurn (P3), testCutKeepsALandedDivergentMark (P4b; mutant: m_divergent.fill(false) at the cut makes the flip-flop hold), testCutKeepsADivergentMark (P4 ii).
- testSuspendedInstantRunsBeforeTheNextEdge (P5), testTwoCutsInOneTickLoseNothing (P6), testSuspendedInstantTakesNoNewCause (P7), testTemporalSuspensionKeepsItsTime (P9).
- testLongMemoryRingTripsAcrossCuts (P8, with a timeout): trips 1, every latch Unknown. Mutant: history reset on resume.
- testResumeChecksTheTripFirst: a state that first repeats exactly at a cut trips at the same round as the uncut run. Mutant: skip the trip check on resume.
- testSettleCountsInstantsThatEnd: a settle with an instant budget of 3 and a cut at 7 rounds ends where the uncut settle ends. Mutant: count resumptions.
- testEditDuringSuspensionWaitsForTheInstant and testModeSwitchDuringSuspensionWaits: results equal those of finishing first, then the edit. Mutants: apply the rebuild immediately; follow the suspension as plain values.
- testCopyResumesASuspendedInstant. Mutant: the copy drops m_suspended.
- testInstantLimitFallsBackSoundly (P10 shape, small injected H_eff): every published memory node is Unknown, the counter's unreached bits are Unknown, the instant ends within M + c rounds after the fallback, and the fallback is counted. Mutants: a plain Unknown (high bits hold); a one-round pulse (a later-woken reader holds, if P11 shows it); off by one.
- testAcyclicInstantNeverReachesTheLimit: a chain of H0 + 10 memory nodes ends exactly. Mutant: a fixed H0.
- P5.22: H_eff at H_eff-1, H_eff and H_eff+1, each shown to fail with the constant moved.

#### openRisks
- The acyclic round bound (M + c) is inferred; if P14 fires, H_eff must be derived differently.
- The soundness and termination of the moves-at-will fallback are inferred (P11, P15). Temporal-mode delayed readers at the fallback are unchecked.
- Deferring edits needs plan 6 to decouple the engine's topology from live Elements, and to decide what a newly added element shows while a suspended instant finishes.
- The exact trip history across suspensions costs memory proportional to the publications made; plan 6 must time it.
- Instants that never end outside H_eff are not proven to exist (P10); if every instant ends in bounded rounds, H_eff and the P5.D9 narrowing can be dropped.
- The analysis's unsound-case claims about as-built (P1-P3, P5-P9) are constructed on paper; none has run yet.

#### dependsOn
- Review item 6 (warned once)
- Review item 7 (a trip's Unknown is plain)
- Review item (b) (pending publications at a mode switch)
- Review item (a) (untimed changes as their own instant)
- P5.D9
- P5.D12
- P5.22
- P5.24
- P5.25 (covering rule)
- P5.3d (ripple chains in random circuits)
- P5.30b6 (plan 6 core)

### P5.4f  changed=True confidence=medium ruling=True

#### finalRecommendation
Support embedded ICs unconditionally. Flatten an embedded IC exactly like a file-backed one, through a definition resolver that matches the app's rule at every depth, including the blob exception. Read the resolved bytes with PandaFile, widened to every format the loader reads.

1. Resolver for an IC record inside a definition.
   (a) The enclosing definition's own registry, by exact key, then by baseName (IC.cpp:213-240). Never the document's registry.
   (b) Then, only when no blob lies between the document and this record, the document's copy of the file. Blob loads get no copies: IC.cpp:348-352, ICLoader.cpp:536, ICLoader.h:112-113.
   (c) Then the file by ExternalFilePath's rule (ExternalFilePath.h:31-43): the path as given, then the bare name, in the folder of the nearest enclosing file. A blob inherits its parent's folder.

2. Where a file's bytes come from. The reference reads the live Scene, which keeps no file copies (Workspace.cpp:633-641 holds them in a local). A file's bytes therefore come from disk when the file is present. When it is gone, they come from the top-level instance's recorded reads (IC::filesRead, keyed by absolute path). Those are the same bytes fileCopiesOf saves as the copy (Workspace.cpp:68-85), so step (b) is read through filesRead. A top-level embedded IC reads scene->icRegistry()->blob(blobName).

3. A new spec sentence, which needs a user ruling. A live IC runs the definition the document holds now: its file if present, else the document's copy of it, or its registry blob. The app must reload an instance on every change to any of these. Where the app does not, that is an app defect with its own row, not a reference exception.

4. Accounting. Reader limits go into an unreadable() list, apart from errorNets(). errorNets() counts two-driver nets only (ReferenceNetlist.h:65). Every oracle and walk asserts that unreadable() is empty for every circuit the app opens. The self-containing test (TestReferenceNetlist.cpp:610-644) becomes a deliberate unreadable case.

5. PandaFile.
   - Accept every format the loader reads (today it refuses anything but FormatRev::current, PandaFile.cpp:459).
   - Read the explicit serialId in preference to a derived one.
   - Read the record name keys 'name', 'fileName' and 'blobName'.
   - Parse 'embeddedICs' and 'blobRegistry', unversioned before 5.1.
   - Be content-tolerant as the loader is (VersionInfo.h:89-94), because the app writes Rev101 headers over older tails.
   This overturns the scope part of the 2026-11-03 ruling for all definitions, file-backed ones included, not only blobs (P5.4g). A user ruling is needed.

6. §2.14. definitionsOf() includes blob bytes and the bytes of every file a blob nests.

7. The independence limit is stated. At the top level, the IC's kind and name come from the instance's own resolution (ReferenceNetlist.cpp:79-83). The resolver's tests therefore sit at nested depth.

8. App rows, each pending a probe and a user ruling:
   - A format revision whose IC records name their source explicitly: kind (blob or file) plus the exact key or path. The writer, renameBlob and makeBlobSelfContained emit and rewrite these. The legacy fallback chain is kept only for older revisions.
   - renameBlobReference keeps the record tails, so a nested record still names the old key and falls through to disk (ICRegistry.cpp:612-635).
   - Two different files with one baseName collapse onto one blob (ICRegistry.cpp:533-536).
   - Copies are keyed by bare file name, first copy wins, so different files with one name collide (Workspace.cpp:60-61, 74-85; ExternalFilePath.h:52-57).
   - Copies are saved but never used beneath a blob, and fileCopiesOf skips embedded ICs (Workspace.cpp:66).
   - Both rewrites stamp FormatRev::current over an older tail (Serialization.cpp:326-331).
   - The blob skip-reload ignores the files the blob nests (IC.cpp:229-230), and the file watcher does not reload blob instances.
   - createEmbeddedIC: the instance's definition differs from the registry's copy.

#### howItChanged
The decision is the corrected proposal's (support unconditionally, read the blob registry). It is changed in seven ways.
1. PandaFile is widened to every format the loader reads, because the shipped case is format 5.1 blobs. That overturns the 2026-11-03 scope ruling for all definitions.
2. A full resolver replaces 'read the registry': own-registry exact key, then baseName, then a copy only outside blob scopes, then the file with the bare-name fallback.
3. A gone file's bytes come from the instance's recorded reads, not a copy lookup the Scene cannot supply.
4. A new spec sentence, 'stored now', with app reload obligations.
5. unreadable() is split from errorNets().
6. §2.14 identity includes blob bytes and the files a blob nests.
7. App rows: an explicit-reference format revision, and the defects found by reading.

#### rationale
The decision itself, flatten embedded ICs unconditionally, holds under all three critiques.

**The spec gives a blob's definition no rule of its own.** The app builds blob-backed and file-backed instances through the same deserializeAndLoad (ICLoader.cpp:403-453, verified). The reference today does three wrong things:
- It reports Unknown where the spec gives levels.
- It charges a reader limit to errorNets (ReferenceNetlist.cpp:158-160, verified).
- It reads every nested record as folder/icName (ReferenceNetlist.cpp:232, verified). That silently reads a same-named file where the app reads the enclosing definition's blob.

**The shipped case needs the format widening.** Examples/nested.panda is one of the 21 walked examples, and it holds format 5.1 blobs nested two deep. Its inner record, 'chain_c.panda', resolves only through the baseName fallback. The analysis and two critiques found this by independent read-only decodes; I did not re-decode. PandaFile refuses anything but the current format (PandaFile.cpp:459, verified). The app never upgrades blob bytes; makeBlobSelfContained and renameBlobReference re-head the payload but keep the record tail as it was (ICRegistry.cpp:567-591, 612-635, verified). So 'support it' under the 2026-11-03 scope would still refuse the only shipped case. That scope was justified by 'fixtures the tests write' (ledger log line 255, verified), and that justification fails here. The other options fail too:
- Regenerating fixtures (O5) fits the data to the reader.
- Upgrading blobs in the app (O6) routes the upgrade through the loader and writer the reference must not share.
So the reader is widened, for every definition. The tests also keep old IC files old (TestUtils.cpp:107), so P5.4g's ruling is the real one.

**Every critique was right that O7's file-copy step misstates the app. I verified this.**
- IC::loadFromBlob passes no copies (IC.cpp:348-352).
- ICLoader::loadFromBlob calls deserializeAndLoad without them (ICLoader.cpp:536), and the parameter defaults to nullptr (ICLoader.h:112-113).
- So subCtx.fileCopies is null beneath any blob. Only file loads and file-copy loads pass copies down (ICLoader.cpp:247, 422; IC.cpp:244, 263).

The spec critique was also right that the Scene keeps no copies: they are a local in WorkSpace::load (Workspace.cpp:633-641, verified). A by-name copy lookup therefore has no input, short of re-reading the document (O8's problem). The instance's recorded reads are the real source, and they equal what the next save writes as the copy: fileCopiesOf packs definitionFileBytes and filesRead (Workspace.cpp:68-85, verified). So 'disk if present, else the recorded bytes' covers the copy case without a separate step.

It also matches the app's effective rule on open: reloadChangedFileCopies reloads every present file that changed and keeps the copy only for a file that is gone or unchanged (ICRegistry.cpp:211-233, verified). That is disk first in effect. The analysis's copy-before-file order inside definitions would claim the copy's level where the app runs the changed file.

**I adopted the file step's bare-name fallback.** The app tries the bare name when the stored path does not name a file (ExternalFilePath.h:31-43, verified). Neither line 232 nor O7 does this.

**The churn critique's explicit-reference revision is adopted as an app row with a user ruling, not as a probe-gated maybe.** The ambiguity is visible in code now. One record string can mean an exact blob key, a baseName key, a copy or a file, with blobs shadowing files (IC.cpp:213-264). renameBlobReference changes only the registry key and keeps the record tail byte for byte (ICRegistry.cpp:620-635, verified). By reading, a renamed nested blob's records then match neither key, get no copies (blob scope), and fall to disk or throw. The probe confirms that outcome; it is not needed to see the design flaw.

The reference must still implement the legacy chain, because old files and nested.panda use it. So testBlobShadowsSameNamedFile stays, labelled as legacy reading. This costs an app format revision, a writer change and a migration (plan 6 or 8, or plan 4's format work). There is no per-tick cost.

**The 'which definition runs' sentence is needed, and I chose 'stored now'.** The spec critique showed the analysis mixed three sources: disk now, registry now, and recorded bytes. 'Built from' (the instance's snapshot) would make the oracle blind to the app failing to reload, which is a real defect class: the blob skip-reload checks only blob bytes (IC.cpp:229-230, verified), and createEmbeddedIC's instance differs from the registry's blob (analysis, verified). 'Stored now' makes each such gap a visible app row. It is a new spec rule, so it needs the user's ruling.

**The unreadable/errorNets split follows §2.0.** Error is a tag on conflicts, and a reader limit is not one. The circular test (TestReferenceNetlist.cpp:610-644, verified) is a live instance whose file later becomes unloadable. It is not a circuit the app opens, so the empty-list assertion is scoped to opened circuits and that test becomes an explicit unreadable case.

**Running cost in the app.** None for the reference, which is test code. The app fixes cost the following, none per tick:
- explicit references: nothing per tick, one rewrite pass on rename or embed;
- reloading blob instances when a nested file changes: one reload per change;
- correct blob headers: one re-encode on embed or rename.

#### rejectedOptions
- {"option": "O1 keep the limit", "why": "Unknown where the spec gives levels, a reader limit counted as Error, the silent misread at ReferenceNetlist.cpp:232, and the shipped nested.panda left unchecked."}
- {"option": "O2 refuse loudly", "why": "Sound, but covers less than the app accepts. Embedded ICs are a first-class feature (palette drag, Add embedded IC, inline save)."}
- {"option": "O3 read through the instance", "why": "Shares ICLoader and Serialization, which the 2026-11-03 ruling rejected. Loader errors would be shared, not caught."}
- {"option": "O4 current format only", "why": "Refuses the only shipped case (5.1 blobs, PandaFile.cpp:459), and the app never upgrades a blob's records."}
- {"option": "O5 regenerate fixtures", "why": "Fits the data to the reader and discards the real old-format cases. Users' blobs stay outside the oracle."}
- {"option": "O6 app upgrades blobs", "why": "The upgrade round-trips through the loader and writer, and the snap can change pin order. Old blobs remain until the next save."}
- {"option": "O7 as written (copy step at every depth)", "why": "It misstates the app at blob boundaries, and the copy has no input in the Scene. It is replaced by the corrected resolver."}
- {"option": "O8 read the whole document from bytes", "why": "The reference reads the live circuit (edits, rebuilds, \u00a72.14), which no file holds."}

#### critiquesAdopted
- All three: inside a blob scope the app passes no file copies (IC.cpp:348-352, ICLoader.cpp:536, ICLoader.h:112-113). The resolver applies copies only where no blob lies between the document and the record.
- Spec: the Scene holds no copies (Workspace.cpp:633-641). A gone file's bytes come from the instance's filesRead, which equals the copy fileCopiesOf saves (Workspace.cpp:68-85).
- Spec: the app's effective open-time rule is disk first for present files (reloadChangedFileCopies, ICRegistry.cpp:211-233). Copy-before-file inside definitions would contradict it.
- Spec: the file step needs ExternalFilePath's bare-name fallback (ExternalFilePath.h:31-43).
- Spec: a spec sentence on which definition a live IC runs. I chose 'stored now' with app reload obligations; it needs a user ruling.
- Spec: the unreadable-is-empty assertion is scoped to circuits the app opens. The circular test becomes an explicit unreadable case.
- Spec and evidence: the top-level resolution comes from the instance. This limit is stated, and the resolver tests sit at nested depth.
- Churn: a format revision with explicit IC references (kind plus key or path) becomes an app row needing a ruling. The legacy chain is kept for older revisions only.
- Churn and spec: an app row for copies keyed by bare name, first copy wins (Workspace.cpp:60-85, ExternalFilePath.h:52-57).
- Churn and evidence: an app row for copies saved but never used beneath a blob, and for fileCopiesOf skipping embedded ICs (Workspace.cpp:66).
- Churn and evidence: an app row for the blob skip-reload ignoring nested files (IC.cpp:229-230); §2.14 identity includes them.
- Churn: the format-scope ruling is presented as P5.4g's, for all definitions, not only blobs.
- Evidence: renameBlobReference also writes a FormatRev::current header over an older tail (ICRegistry.cpp:612-635, Serialization.cpp:326-331). PandaFile must be content-tolerant like the loader, and an app row asks for correct headers.
- Evidence: the seven Tests/BackwardCompatibility/*/nested.panda files with embedded registries (as reported by the evidence critique's decode) become the differential cases for multi-format registries.
- Evidence: PandaFile must take explicit serialIds first in every format (PandaFile.cpp:342-348 always derives them).

#### critiquesRejected
- Churn's implication that the legacy resolution chain should not be the reference's rule: it must be, for every older revision, because nested.panda and the BackwardCompatibility corpus use it. Only the current revision's rule should change, through the explicit-reference row.
- Spec's option 'built from' for the definition a live IC runs: it would hide the app's failures to reload (IC.cpp:229-230; the createEmbeddedIC instance against the registry). 'Stored now' makes each such failure an app row. Both remain for the user to rule on.
- Churn's point that reading filesRead is a step back toward O3: rejected as material. These are raw bytes that the reference still parses itself, and the path is the reference's own resolution. A mismatch in lookup shows up as unreadable, not as a wrong value.

#### rulingsTouched
- 2026-11-03 second-reader ruling (ledger log 254-256): keep the independence; overturn the scope 'current writer's format only' for all definitions. User ruling needed.
- P5.4g's note 'a file of an older format is refused': changes with that ruling.
- P5.4f's open decision: answered, read embedded ICs unconditionally.
- Plan §4.4 (lines 1022-1024) and the class comment at ReferenceNetlist.h:45-50: the limit is removed.
- New spec sentence (§2.13 and §2.14): a live IC runs the definition the document holds now, and the app must reload on every change. User ruling needed.
- §2.14 identity: includes blob bytes and the files a blob nests.
- Format (plan 4's domain, the work in plans 6 or 8): a revision with explicit IC references. User ruling needed.
- Guide 'File copies' (DEVELOPER_GUIDE.md:1333-1345): either 'a copy stands for its file' extends beneath blobs (app fix) or the exception is documented. User ruling needed.
- P5.4d (build from PandaFile records): compatible. The resolver hands it a PandaFile; a nested IC's pin count comes from its resolved definition.
- P5.4e (keyed parameters): applies to blob definitions and to each format's 'since' versions.

#### probesNeeded
- Rename (scratch test): registerBlob a parent nesting simple_and, renameBlob to renamed_and, remove simple_and.panda, then load the parent. If it throws or reads disk, the defect is confirmed (expected from ICRegistry.cpp:620-635 and IC.cpp:213-265). If it loads the renamed blob, the records are rewritten somewhere reading missed.
- baseName collision: a circuit with a.x.panda (Not) and a.y.panda (buffer), embedded with registerBlob. If both instances read one definition, it is an app defect, and the explicit-reference revision fixes it.
- Copy beneath a blob: a document whose file-backed IC nests a blob that nests f.panda. Save, delete f.panda, reopen. If it throws, copies never apply beneath blobs; the ruling is between an app fix and documenting the exception.
- Copy bare-name collision: two files sub1/x.panda and sub2/x.panda nested by different files. Save, delete both, reopen. If both read one copy, it is an app defect.
- Header over an older tail: registerBlob or rename a 4.5 or 4.6 file and decode the result. If the header reads 101 over 4.x records and the loader misreads them, it is an app defect. If it loads, PandaFile must match the loader's tolerance.
- Blob nesting a disk file: change the file, then make a label edit. If the instance keeps its old inside, the app defect is confirmed under 'stored now'.
- nested.panda serialIds: compare the explicit ids to (id<<16)|index. Either way PandaFile takes explicit ids first; if they differ, the test is mandatory.
- Current reference on nested.panda: expect errorNets()==1 and the LED reading Unknown, which confirms that today's walk is meaningless.

#### specChanges
- Plan §2.13 and the guide's 'ICs and the Reset Source': an IC is flattened from its definition wherever the document keeps it (its file, the document's copy, or a blob in the document or in the enclosing definition). Where it is kept changes nothing. A live IC runs the definition the document holds now, and the app reloads on every change to it.
- Plan §2.14 and the guide's 'Rebuilds': the definitions an IC was built from include blob bytes and every file a blob nests.
- Plan §4.4: remove the embedded limit. State the reader's format scope (every format the loader reads), the resolution order including the blob exception for copies, the disk-or-recorded-bytes source, unreadable() apart from errorNets(), and the top-level independence limit.
- Guide 'The .panda File Format': document 'embeddedICs' and the legacy 'blobRegistry' (each blob in its own revision; unversioned stream before 5.1), the legacy record keys 'fileName' and 'blobName', and the legacy resolution order. Add the explicit-reference revision if ruled.
- Guide's status paragraph (lines 903-905): the reference flattens file-backed, copied and embedded ICs alike.
- Ledger: rule P5.4f. Rewrite P5.4g's scope. Add a row for the unreadable/errorNets split, and app rows for: explicit references; rename leaving record tails; baseName collapse; copy bare-name collision; copies unused beneath blobs and fileCopiesOf skipping embedded ICs; current headers over older tails; blob skip-reload and file watcher ignoring nested files; the createEmbeddedIC instance against the registry.

#### codeChanges
- Tests/Common/PandaFile.{h,cpp}: accept every format the loader reads, version-gated after App/IO/VersionInfo.h but content-tolerant. Read explicit serialIds first. Parse 'embeddedICs' and 'blobRegistry' with a bounded reader (Qt_5_12 from 5.1). Read the record names 'name', 'fileName' and 'blobName'.
- Tests/Common/ReferenceNetlist.{h,cpp}: replace m_icFiles with a DefinitionSource (kind, bytes, folder, identity, inBlobScope). Top level: an embedded IC reads icRegistry()->blob(blobName); a file-backed IC reads the file from disk, else filesRead(). Nested records: own registry exact key, then baseName, then the file by ExternalFilePath's rule in the inherited folder, from disk or else the top instance's filesRead. A copy step applies only outside blob scopes, served by filesRead. loadDefinition takes a source, and m_definitionsRead appends blob bytes.
- Tests/Common/ReferenceNetlist.{h,cpp}: add unreadable() for the circular, missing, unknown-type, bad-wire and unparsable cases. errorNets() counts two-driver nets only. Rewrite the class comment.
- Every oracle and walk asserts unreadable() is empty for circuits the app opens.

#### testsAndMutants
- testEmbeddedIcMatchesItsFileTwin. Mutant: put back ReferenceNetlist.cpp:158-160.
- testShippedNestedExampleReadsNand (nested.panda, 5.1 blobs two deep). Mutants: drop the baseName fallback; resolve in the document's registry; refuse non-current formats; derive serialIds.
- testBlobShadowsSameNamedFile (nested, labelled legacy). Mutant: line 232's file reading.
- testCopyNotUsedBeneathBlob: a blob nesting f.panda, with the file gone and a copy present. The reference matches the app's ruled behaviour. Mutant: apply copies in blob scopes.
- testBareNameFallback: a stored path that does not name a file resolves by its bare name. Mutant: drop the fallback.
- testGoneFileReadsRecordedBytes: a file-backed IC whose file is deleted in session. Mutant: read disk only.
- testEmbeddedIcIdentityAcrossRebuild (§2.14): a label edit keeps state; UpdateBlobCommand resets it. Mutants: ignore blob bytes; hash something a label changes.
- testUnreadableIsNotAnErrorNet: rewrite TestReferenceNetlist.cpp:642 to unreadable() >= 1 and errorNets() == 0. Mutant: route unreadable entries into errorNets.
- testReaderAgreesWithTheLoaderOnEveryFormat over Tests/BackwardCompatibility, naming the seven nested.panda files with embedded registries. Mutant: break each format branch once.
- Registry bounds: a truncated or oversized map is refused. Mutant: drop the count check.
- §4.12 walks include nested.panda with unreadable() empty.

#### openRisks
- The format widening is large: a codec for each revision (flat binary formats before 4.1, ptr-keyed ports 4.1.9 to 4.3, uncompressed payloads before Rev100, unversioned registries before 5.1, per-parameter 'since' versions).
- The 'stored now' ruling makes app reload gaps into oracle failures, which may block walks until the app rows are fixed.
- The explicit-reference revision touches the format owned by plan 4. Its migration must keep the legacy reading exact.
- Not re-verified by me: the decodes of nested.panda and the BackwardCompatibility files (taken from the analysis and the critiques' read-only scripts). All probe outcomes are inferred from reading.

#### dependsOn
- P5.4d
- P5.4e
- P5.4g
- §2.14 identity rows
- 2026-11-03 second-reader ruling

### (f)  changed=True confidence=high ruling=True

#### finalRecommendation
Make the premise a stated, enforced property of the memory types, and make survival one rule written once. Delete the branch with no rebuild-time assertion and no read-time instance check.

1. Spec, §2.6 (or §2.2 beside the bound): "A memory element's ports are fixed by its type: D and T flip-flops have 4 inputs, JK and SR flip-flops 5, the D and SR latches 2, and each has two outputs (Q, ~Q)." §2.2's "a memory node at most 5" becomes equality with the type's count.

2. Spec, §2.14, rewritten once together with item (j):
   - "A node survives a rebuild when its element keeps its place (its top-level element's id and, inside an IC, the definitions that IC was built from and its index path), its type and its output count. A survivor keeps its published outputs, and a surviving memory node also keeps its stored state and last control levels. Any other node is new: a new memory node shows Q low and ~Q high at once and makes its fresh sample (§2.6)."
   - Drop "clock phase" and "when its kind and port counts are unchanged, and otherwise starts fresh".
   - This also removes a conflict already in the text: "keeps its id and output count" literally covers a morph, which keeps its id (Commands.cpp:1274-1278), while "one morphed to another type is a new node".
   - "Fabricates no edge" is reworded under (j)'s ruling, because keeping the last control levels is what makes a rewired clock an edge.
   - §3 gets no leaning for a future variable-port memory type. The compile-time rule forces that ruling when such a type is added.

3. App: in validate() (App/Element/ElementInfo.h:41-62), add `group == Memory ⇒ minInputSize == maxInputSize && minOutputSize == maxOutputSize == 2`. The existing per-type static_assert(validate(constraints)) then enforces it at compile time. It lands in plan 5, as the enforcement of the premise plan 5's spec states.

4. Reference:
   - Delete keepsState and its else-if (ReferenceSimulator.cpp:1330-1341). A surviving memory node copies oldMemory; a non-survivor sets Q Inactive and ~Q Active.
   - Encode the type in exactly one place. keyOf gives place only, so drop the types at :168 and :174. One helper `survives(before, node)` = same place && same type && same output count, used at both :1296 and :1351, so the two sites cannot drift.
   - No hard-failure mechanism, so (f) no longer depends on P5.20.

5. Tests:
   - A type-set test: isReferenceMemory == ElementGroup::Memory, and those types have fixed ports.
   - A D→JK morph test, beside the existing D→T one.
   - M32 redefined as "the survival predicate ignores the type".

6. Separately, as its own row under P5.4d, widened from nested ICs to every record: the reference's definition reader compares each record's port-key counts with the element it built, and reports a mismatch through recordError. This is the one place a wrong memory port count can reach the reference today.

#### howItChanged
The corrected proposal is a hard assertion at the rebuild that a surviving memory node's input count is unchanged. The final recommendation differs from it in seven ways:

1. **No rebuild-time assertion.** The premise, fixed memory ports, becomes a spec property (§2.6/§2.2) and a compile-time rule in validate().
2. **Survival is one rule**, written once in spec and code: place, type and output count. The type moves out of keyOf into one shared predicate, so no check is masked by a twin.
3. **The keepsState branch is deleted.** A surviving memory node always keeps its state, as P5.D19 says.
4. **§2.14 is rewritten together with (j).** "Clock phase" and the "otherwise starts fresh" clause go.
5. **No hard-failure mechanism**, so (f) no longer depends on P5.20.
6. **The analysis's dead readCircuit check is dropped.** The reachable count check belongs to the definition reader, under a widened P5.4d.
7. **The §3 leaning is dropped**, and the as-built branch is described as reading an ambiguous §2.14, not contradicting it.

#### rationale
**The branch cannot be reached (verified).**
- The key already carries the type, at ReferenceSimulator.cpp:168 for the top-level element and :174 inside an IC.
- Survival is that key plus the output count (1295-1296, 1350-1351).
- All six memory types have min == max inputs and two outputs.
- setPortSize silently ignores any size outside [min, max] (Element.cpp:900-907). Only ICLoader changes min or max (ICLoader.cpp:661-666; TestIc.cpp also does, but only on an IC).
- So a survivor's input count could differ only if the type were lost from the key (M32) or a memory type gained variable ports.

The corrected proposal's rebuild-time assertion catches neither cause at its source. A variable-port type would break power-on and every sample, not only rebuilds. The assertion can also fire only through a mutant, so it cannot be broken once in a valid circuit. The fix is to state the premise and check it where it originates: a constexpr rule in validate(), which every memory type's static_assert already runs, at zero run-time cost.

**Adopted from the critiques, each checked against the sources.**
- **One encoding of the type (churn and evidence critiques).** If O5 adds `old type == node.type` while keyOf keeps the type, each check masks the other. M32 would then survive the D→T test, and so would the predicate's own removal mutant. That breaks CLAUDE.md's rule that every new check is broken once.
  - I put the type in the predicate, not the key, for two reasons. First, inside an IC the key's trailing type (:174) is already fixed by the definition bytes (ReferenceNetlist.h:88) plus the index path, so that part of the key cannot be mutated to any effect. Second, the predicate then reads word for word as the spec's survival sentence.
  - Keeping the type in the key as built and adding nothing would also be a single encoding. I prefer the predicate form because the code then mirrors the spec and the two survival sites become one helper.
- **Drop the readCircuit instance check.** node.inputs comes from element->inputSize() after the setPortSize clamp, so the check compares a value with itself and can never fire. The analysis rejected O2 and O4 for being untestable, so keeping this check would be inconsistent.
  - A wrong count can really arrive in loadDefinition (ReferenceNetlist.cpp:217-230, 248). applyPortCounts uses the guarded setInputSize (Goldens.cpp:259-265), so the file's count is silently dropped. inputSlots still maps every key in the file. A wire to a port that does not exist reaches CircuitBuilder::connect, which stops with qFatal (TestUtils.cpp ~896-899).
  - That is malformed input, so the reference's existing recordError channel fits it. It also matches the review's P5.4d proposal, "checked against the file's counts" (REVIEW:220, 454). It is a separate row, not (f)'s mechanism.
- **No hard failure for (f).** The broken invariant is caught at compile time, and the malformed case is an expected condition. The P5.20 exception-vs-qFatal question is therefore not (f)'s to settle. The evidence critique's point that an uncaught exception also aborts the QtTest run (read in the Qt 6.9.3 source) is moot here.
- **"Ambiguous", not "contradicts" (spec and evidence critiques).** §2.14 says a node that keeps its id and output count keeps its published outputs, and then that a memory node "otherwise starts fresh (Q low...)". The branch follows both sentences. testMorphedNodeStartsFresh (TestReferenceSimulator.cpp:2459-2486) tests a non-survivor, so it does not settle the question. The branch goes anyway, because no case reaches it.
- **No §3 leaning toward "a port change is a new node".** §2.14's own gate rule ("an And that loses an input keeps its value") and P5.D19 would make such a node survive. Pre-ruling the opposite for memory would make it a special case. The compile-time rule forces the ruling when such a type arrives.
- **Coordinate with (j).** Keeping the last control levels is exactly what makes a rewired clock an edge (REVIEW (j); ledger P5.7d). The §2.14 bullet is rewritten once, under both rulings.
- **Land the validate() rule in plan 5**, not "plan 5 or 6". It is a one-line static check that enforces the premise of plan 5's own spec text.
- **The test name is corrected.** The existing survivor test is testRebuildKeepsTheStateOfSurvivingNodesAndFabricatesNoEdge (~2312-2333); there is no testSurvivingMemoryKeepsItsState.

**Rejected from the critiques.** None of their points was wrong on the sources.
- The churn critique's claim that the D→T test already catches M32 as built is true. That is why O5's "catches every morph" advantage does not count as a gain.

**Running cost in the app:** none at run time (a static_assert). Plan 6's rebuild matches by place and compares the type and output count, the same cost as today's key compare. It needs no port-count comparison for memory.

#### rejectedOptions
- {"option": "O1 as built: keep the keepsState branch untested", "why": "No case reaches it, because the key carries the type and memory ports are fixed. So it has no test (K22). It narrows P5.D19 with an exception no case reaches, and it reads an ambiguous \u00a72.14 one way without a ruling."}
- {"option": "O2: define a port change as a new node", "why": "It is spec text for a case that is unreachable and untestable. It also contradicts the uniform survival rule: an And that loses an input survives. A future variable-port type should bring its own ruling, which the compile-time rule forces."}
- {"option": "O3: state 'cannot change' and delete the branch with no check", "why": "The premise would stay unenforced. A future variable-port memory type would silently index MemoryState.last out of range (ReferenceSimulator.cpp:1875, 1912, 1925)."}
- {"option": "O4, the corrected proposal: a hard assertion at the rebuild that the input count is unchanged", "why": "It checks the wrong place. A variable-port type breaks power-on and every sample too. It cannot be made to fire without a mutant, and it pulls in P5.20's hard-failure mechanism for no case."}
- {"option": "O5 as analysed (key keeps the type, plus an explicit type predicate or assertion, plus a readCircuit instance check, plus a hard-failure mechanism)", "why": "The double encoding makes M32 and the predicate's removal mutant equivalent. The readCircuit check runs after setPortSize's clamp and can never fire. The hard failure has no case left once validate() enforces the premise."}

#### critiquesAdopted
- churn/evidence: the type in both the key and an explicit predicate makes M32 and the predicate's own mutant equivalent; keep it in exactly one place (chosen: the predicate, key = place only, one helper for both survival sites)
- churn/evidence: the readCircuit instance check runs after setPortSize's clamp and can never fire; drop it
- churn/evidence: the reachable mismatch is in ReferenceNetlist::loadDefinition (applyPortCounts silently drops an out-of-range count; a wire to the missing port qFatals in CircuitBuilder::connect); check it there, reported by recordError, as a widened P5.4d row
- churn: a count mismatch is malformed input (recordError), the broken invariant is caught at compile time, so (f) needs no hard-failure mechanism and no dependency on P5.20
- churn: land the validate() rule in plan 5, no 'plan 5 or 6' or 'alternatively hard-assert' or 'optionally §2.2' hedges
- churn/evidence: O5's claim that it newly catches same-count morphs is overstated; the D→T test already kills M32 by comparison
- churn: §4.4 does not say 'not inherit the app's invariants'; its principle (own reader, no shared loader code) supports the reader-side check
- spec: drop the §3 leaning that a port change makes a new node; under the uniform gate rule and P5.D19 such a node would survive; leave it to a ruling the compile-time rule forces
- spec/evidence: the as-built branch reads an ambiguous §2.14 (sentence 1 keeps published outputs by id and output count; sentence 2 'otherwise starts fresh'), not a contradiction
- spec: the explicit survival sentence also fixes the existing literal conflict between 'keeps its id and output count' (a morph keeps its id) and 'morphed is a new node'
- spec: word the survival sentence to match the code's place exactly (top-level id; inside an IC the definitions and index path), plus type and output count
- spec: rewrite §2.14 together with item (j), since keeping last control levels is what makes a rewired clock an edge against 'fabricates no edge'
- spec: (f)'s and P5.20's 'rulings' are proposals in REVIEW's 'The rulings proposed' table, and landing the validate() rule in App/ within plan 5 needs a scope ruling
- evidence: plan 6's builder assertion of §2.2's bounds is planned, not written
- evidence: the existing survivor test is testRebuildKeepsTheStateOfSurvivingNodesAndFabricatesNoEdge, not testSurvivingMemoryKeepsItsState
- evidence: a memory morph between different port counts is reachable through the MCP morph handler and the next/prev-type shortcut (not verified by me; taken from the critique), so the D→JK test models a reachable edit

#### critiquesRejected
- None rejected on substance. Three points are moot rather than wrong. (1) The evidence critique's finding that an uncaught exception aborts the whole QtTest run, read in the Qt 6.9.3 source (I did not read 6.12's), no longer bears on (f), because (f) needs no hard failure; it belongs to P5.20's ruling. (2) Of the two single-encoding choices the critiques offer (type in the key as built, or type in the predicate), I chose the predicate, because the IC-internal type suffix in the key (:174) is implied by the definition bytes and path and so is an unkillable component, and because the predicate mirrors the spec sentence. The as-built key with nothing added would also be sound. (3) The analysis's preference for a thrown exception over qFatal is dropped along with the mechanism.

#### rulingsTouched
- P5.D19 (approved 2026-10-16, 'survivors keep their outputs and state'): conformed to. The as-built exception is removed.
- §2.14 / DEVELOPER_GUIDE.md ~1145-1150: amended (explicit survival rule, 'clock phase' and the 'otherwise starts fresh' clause removed). Needs the user's ruling, written together with (j)'s.
- Review's proposed ruling for (f), 'Cannot change; stated in §2.14' (REVIEW:462), and the corrected 'hard assertion': replaced by the compile-time rule plus deletion. Needs the user's ruling.
- P5.4d's proposed ruling, 'checked against the file's counts' (REVIEW:454), only for nested ICs: widened to every record of a definition. Needs the user's ruling.
- P5.8a's M32 ('a key that ignores the type'): redefined as 'the survival predicate ignores the type'. Ledger note.
- P5.20's proposed 'a hit pass cap fails hard': decoupled. (f) no longer needs its mechanism.
- §2.2 'a memory node at most 5; plan 6's builder asserts both': tightened to equality with the type's count.
- §4.3 'every logic and memory type at random port counts': reworded.
- Plan 5's scope (the spec and the reference): the validate() rule touches App/Element/ElementInfo.h in plan 5. Needs the user's ruling on placement.

#### probesNeeded
- Scratch tree: replace the old branch's body with qFatal when survives && the input counts differ, run all of test_wiredpanda and the reference walks, then revert. If it is never hit, the reading is confirmed empirically and the branch is deleted. If it is hit, some path changes a memory node's ports under one key; fix that path first.
- Scratch tree: add the validate() rule and set DLatch's maxInputSize to 3. The build must fail at its static_assert.
- Scratch tree: load a definition .panda whose DFlipFlop record has 5 input keys, once with the 5th key unwired and once with it wired, through ReferenceNetlist. If unwired: a silent 4-input element, error count 0. If wired: a qFatal in CircuitBuilder::connect. Either result settles the failure mode today and what the new reader check's test expects.

#### specChanges
- §2.6 Memory (or §2.2): add 'A memory element's ports are fixed by its type: D and T flip-flops have 4 inputs, JK and SR flip-flops 5, the D and SR latches 2, and each has two outputs (Q, ~Q).' In §2.2, 'a memory node at most 5' becomes 'a memory node its type's fixed count'.
- §2.14 first two bullets, rewritten together with (j)'s ruling: 'A node survives a rebuild when its element keeps its place (its top-level element's id and, inside an IC, the definitions that IC was built from and its index path), its type and its output count. A survivor keeps its published outputs whatever its inputs did (an And that loses an input keeps its value), and a surviving memory node also keeps its stored state and last control levels. Any other node is new: a new combinational node starts at its result against the published values; a new memory node shows Q low and ~Q high at once and makes its fresh sample (§2.6). Loading a file is power-on.' Remove 'clock phase' and 'when its kind and port counts are unchanged, and otherwise starts fresh'. Reword 'fabricates no edge' to match (j).
- §3: no leaning for a variable-port memory type. One sentence: fixed ports are enforced at compile time, so a type that gains variable ports must bring its own ruling on survival and on its new ports' last levels.
- §4.3: 'every logic type at random port counts (memory types have fixed ports)'.
- DEVELOPER_GUIDE.md 'Simulation Semantics': the 'Rebuilds, Mode Switches and Snapshots' text (~1145-1150) and 'Memory' get the same edits.
- §9 handoff to plan 6: rebuild survival = place && type && output count; memory state is carried for every survivor with no port comparison; the builder's §2.2 memory bound is equality with the type's count.
- Review (f), ledger P5.7d (f), and P5.8a: record the ruling. Redefine M32 as 'the survival predicate ignores the type'. Remove the 'Question for the plan' at ReferenceSimulator.cpp:1333-1334.
- New ledger row (or P5.4d widened): the reference's definition reader checks every record's port-key counts against the element it built and reports a mismatch through recordError.

#### codeChanges
- Tests/Common/ReferenceSimulator.cpp:1330-1341: delete keepsState and the else-if. For Kind::Memory: if survives, m_memory[index] = oldMemory.at(was); else Q Inactive, ~Q Active. The comment cites §2.14/§2.6 and has no question.
- Tests/Common/ReferenceSimulator.cpp:165-177 keyOf: the key gives place only. Drop the top element's type at :168 and the element's type at :174, and update the doc comment.
- Tests/Common/ReferenceSimulator.cpp:1295-1296 and 1350-1351: one helper, e.g. `bool survivesAs(const Node &before, const Node &node)` returning before.type == node.type && before.outputs == node.outputs, called with the node found by the place key at both sites.
- App/Element/ElementInfo.h validate() (41-62): add `if (c.group == ElementGroup::Memory && (c.minInputSize != c.maxInputSize || c.minOutputSize != 2 || c.maxOutputSize != 2)) { return false; }`. The existing static_assert(validate(constraints)) in each memory type's .cpp (line 19) enforces it.
- Tests/Common/ReferenceNetlist.cpp loadDefinition (~217-230): after applyPortCounts, if element->inputSize() or outputSize() differs from the record's key counts (Demux's input exception as in applyPortCounts), call recordError and do not register or wire that element. Belongs to the widened P5.4d row, not to (f).
- No hard-failure mechanism is introduced for (f); P5.20 decides its own.

#### testsAndMutants
- Probe or mutant for validate(): in a scratch tree with the rule, set DLatch's maxInputSize to 3 and build. The build must fail at DLatch's static_assert. If it builds, the rule is not wired as assumed.
- TestReferenceKernels::testMemoryTypesHaveFixedPorts (new): over every ElementType from the factory, isReferenceMemory(type) == (group == Memory), and each such type has min == max inputs and 2 outputs. Mutant: drop SRLatch from isReferenceMemory (ReferenceKernels.cpp:247-260); it must fail.
- testMorphedNodeStartsFresh (existing, D→T, equal counts): re-run against 'survival predicate ignores the type' (the new M32). It must fail by comparison (kHigh vs kLow), as M32 did on the key.
- TestReferenceSimulator::testMorphedNodeWithOtherPortsStartsFresh (new): a D flip-flop holding 1 with its clock high is morphed, keeping its id, to a JK (5 inputs). It shows kLow at once and still kLow after runInstant. Under the same mutant it fails, but by an out-of-range read of MemoryState.last (a QVector::at assert in debug), not cleanly. The clean kill is the D→T test. This test exists to pin a reachable port-changing morph.
- Mutant: a surviving memory node does not copy oldMemory. testRebuildKeepsTheStateOfSurvivingNodesAndFabricatesNoEdge (~2312-2333) and testIcInstanceKeepsItsStateAcrossARebuildAndAReloadThatKeepsItsDefinition (~2398-2440) must fail.
- Mutant: the survival helper ignores the output count. A test with an element whose output count changes under the same id must fail. Check that one exists; if not, add it.
- Widened P5.4d row: a crafted definition with a DFlipFlop record of 5 input keys, and a DLatch record of 3, loaded through ReferenceNetlist, gives recordError counts of 1 each, and no qFatal. Mutant: no check. The test must fail, by a zero error count or by a qFatal in CircuitBuilder::connect if a wire reaches the missing port.

#### openRisks
- That no run-time path changes a memory instance's port count is established by reading only. Probe 1 confirms it empirically.
- Under the type-ignoring mutant, the D→JK test fails by an out-of-range read (a debug assert or UB), not by comparison. The D→T test is the clean kill.
- I did not verify myself that a memory morph between different port counts is reachable through the MCP handler and the next/prev-type shortcut; it comes from the evidence critique. The recommendation does not depend on it.
- Moving the type out of keyOf changes the key format. Any other consumer of Node::key must be checked; grep shows only ReferenceSimulator.cpp:458, 1275, 1295 and 1350.
- Whether an output-count-change survival test exists today was not checked.

#### dependsOn
- (j) a rewired clock at a rebuild: same §2.14 bullet, write together
- P5.4d nested ICs: the reader-side count check widened to every record
- P5.20 pass cap: decoupled, no shared mechanism needed
- P5.8 / P5.8a: keyOf and M32
- P5.7d (f)

### T8+P5.7c  changed=True confidence=medium ruling=True

#### finalRecommendation
The two items are not alike, so they should not share the rule that "the simpler rule wins". Replace that rule with an order of criteria for both:
1. Soundness against an exact oracle.
2. Precision.
3. Termination.
4. Uniformity with the neighbouring rules.
5. Running cost in the app, named as cost.
6. Wording, last.

**P5.7c: keep the tie pulse for now, then remove it together with what the pulse stands in for.**
- **Why not drop it now.** The analysis's P-3 (drop the pulse at ReferenceSimulator.cpp:1569 on its own) is unsound by reading. Today the pulse is the only thing that covers the order in which a tie from an old Unknown leaves the slot at Unknown, or lands the due level before another cause's change. Gates enumerate only sets of events. Memory and loops branch on a divergent slot at the two levels only (:1892-1910, the comment at :2046, :2074). So without the pulse:
  - The spec critique's circuit loses a possible clock rise. N = Or(u, e) is delayed and tied from U toward 1. G = And(N, e) clocks a D flip-flop. G reads a clean U to 0, so the flip-flop holds kLow, but one order takes G from U to 1, a possible rise.
  - The analysis's own probe P1 latch loses U as a value. In the order where M comes first, N stays U, G is U and the latch ends at U. So HEAD's kUnknown is the sound answer, and P1 is not a precision case.
- **The end state** is one joint change, each part a user ruling under §4.2:
  - (a) A divergent mark carries its orders' values, Unknown included, as §2.8 already says ("one value per order"). For a tie, the merge is an optional event of its publisher: it happened (due) or did not (old). Gates enumerate it as a member of the sets of events, and memory and loops branch over {old, due} instead of {0, 1}. This is P-5, folded into this item, not split off.
  - (b) Only then remove the tie pulse (:1569) and §2.10's "or a pulse where the old value was Unknown". Re-examine §2.8's mark-turn pulse (:1806-1812, the rule P5.6c said survives) in the same change, since it has the same shape. Drop it only if the probes below show the value-set reading covers it.
  - (c) Make the tie trigger exact.
    - A tie exists only where some order of the other causes' changes supersedes the due result. The enumeration covers subsets of the other causes' changes, every value of a pulsing input, and the value set of a changing divergent input.
    - For a node fed back to itself through zero-delay logic, withhold its own publication and re-evaluate its cone. Tying conservatively on any other-cause change is a rejected fallback, not an equal choice.
  - (d) Fix §2.10's inertial rule. Its text ("superseding any publication it has pending") contradicts :1621-1632. The code keeps a pending result equal to the new one, as VHDL's inertial delay does. Fix the spec text to match the code.
  - (e) testTieFromUnknownPublishesAPulse is not a tie: its And reads a switch at 0, so the re-evaluation equals the due 0. Rewrite it to expect ties 0 and the flip-flop kLow, and add genuine ties from an old Unknown.
- **Until (a) lands, :1569 stays**, so the reference is never unsound in between.
- **Cost:** per tied slot, two options in the gates' enumeration, and up to 3^k memory and loop branches instead of 2^k. Ties need exact time coincidences.

**T8: keep the drop as the current rule, but let an oracle decide it.**
- **The current rule.** At a trip, the cycled memory's publications are replaced by its Unknown. The rest land without their pulses, marks kept (withoutPulses(pending, true), :1660, :1677-1692). A pulse that changed its slot's value becomes that change, as shipped §2.9 says.
- **Correct the analysis's wording.** "Land as plain values" is wrong for trips; it holds only at the budget stop (:1489).
- **The basis given for now** is the trip's meaning (every publication due at the trip belongs to the cycle) and uniformity with the cycled memory. Not simplicity: keep and drop are one sentence each.
- **Leave termination out of the basis** until probe T1 runs. P5.D9's basis is about pulses left out of the state's hash, not pulses kept at a trip.
- **Do not commit to drop in advance.**
  - Extend §4.6's exact rounds so that a branch whose rounds revisit a state has the merge of its sink component as its outcome. That is §4.6's own rule for a loop's runs, but applying it to rounds is a new oracle definition, so it needs a user ruling.
  - Then compare drop, keep, and "the loop's due publications land as a divergent Unknown" on a targeted circuit (T1) and on the feedback draw (T2).
  - The option that is sound and most precise wins. If no circuit tells them apart, drop stays and the negative result (draw, seeds, count) goes into §2.9 and the ledger.

#### howItChanged
The corrected proposal treated T8 and P5.7c alike: search for a separating case, and if none exists, the simpler rule wins and is argued in the spec. This recommendation departs from it in four ways:
(1) Simplicity is replaced by an explicit order of criteria: soundness against an exact oracle, then precision, termination, uniformity, running cost, and wording last.
(2) For P5.7c, cases are predicted by reading, and in both of them the tie pulse is what keeps the reference sound: the spec critique's flip-flop clocked by And(N, e), and the analysis's own P1 latch. So the pulse is not dropped on "unobservable". It is kept until divergent marks carry their orders' values, Unknown included (P-5, folded in, which §2.8's text already requires). Then it is removed together with a re-examined mark-turn pulse, an exact trigger, the inertial-rule text corrected in §2.10, and a rewritten tie test.
(3) For T8, the drop stays as the current rule, on the trip's meaning and uniformity. Its §2.9 wording is corrected to "marks kept", and the termination argument is withheld until probe T1 runs. The final choice goes to an extended §4.6 oracle, a new oracle definition that needs a user ruling, instead of a search judged by oracles that cannot contain a trip.
(4) The analysis's P-3, which drops the tie pulse alone, is rejected as unsound by reading.

#### rationale
**Where the critiques disagree with the analysis, checked against the sources myself.**

1. **P-3 is unsound. Spec critique adopted, verified by reading, not run.**
   - At a tie the reference sets the merge to {Unknown, pulse = !isLevel(old), divergent, covering} (ReferenceSimulator.cpp:1564-1572).
   - Without the pulse, a reader sees the tied slot as before U, now U, not a pulse, not a cause (no change of value), and not steady. Steady needs reading.divergent && reading.wasDivergent (:1735), and wasDivergent comes from m_divergent, which is false for a fresh merge (:1522-1524).
   - In G = And(N, e), with e falling by another cause: at(0) = And(U, 1) = U and at(all) = And(U, 0) = 0. There is no third value and no grown set returns the old value (:1820-1838). markTurns needs !isLevel(next) (:1806), and next is 0. `moving` is empty. So G is a clean U-to-0 event. It carries no divergent mark, because marked requires !isLevel(next), and no covering, because decidedByLevels needs an Unknown output (:532).
   - The flip-flop clocked by G reads previous U, current 0. The kept-clock rule needs both sides non-levels (ReferenceKernels.cpp:154-157), so this is a U-to-0 reading that cannot rise, and the flip-flop holds.
   - The order in which N's due 1 lands first takes G from U to 1, which §2.3 reads as a possible rise. With data 1, that order stores Unknown.
   - §4.10's oracle ("ties ... run in every order; each instant starts from four-state values"; sound only where the simulator reads Unknown or the one value every final holds) therefore requires Unknown, and the mutant's kLow is unsound.
   - At HEAD, the pulse makes N a moving input, so G pulses (:1813-1817) and the flip-flop's clock moves at will. That is sound.

2. **Probe P1 points the other way. Evidence critique adopted, hand trace.**
   - The analysis read the old Unknown as a hidden level. But referenceMemoryStep runs several changes in every order, each order's state carried on (ReferenceKernels.cpp:279-295), and singleStep reads an Unknown both ways (:147-165).
   - In P1's M-first order, the latch's enable goes to U while its data falls, and that order ends at U.
   - Level branching (:1892-1910) never reproduces U as a value, so the mutant's kLow would be unsound. HEAD's kUnknown is sound.
   - P1's verdict also depends on P5.6e (orders per input). The analysis's "the same either way" is wrong.

3. **So P-5 cannot be split off.**
   - §2.8 says a divergent Unknown "stands for one value per order". The reference branches on levels only (the comment at :2046; :1781, :1908, :2074). That is a spec-conformance defect, and the pulse is what hides it today.
   - P-5 also fixes the old tie test on its own terms. Branching the And over {U, 0} instead of {0, 1}: U to U is kept with no edge, and U to 0 cannot rise, so the flip-flop reads kLow (test at TestReferenceSimulator.cpp:1982-2005).

4. **The mark-turn pulse has the same shape. Churn critique adopted in direction.**
   - At :1806-1812, an output that stays Unknown while its mark turns publishes a pulse. Once :1569 is gone, Not(N) still pulses this way.
   - Its correctness argument matches the tie's: each order moves at most once. Its gap matches too: without value sets, readers lose an order's U.
   - So it is decided in the same change, by the same probes, instead of being kept by P5.6c's "readers already branch on divergent inputs". That claim is false for the reason in point 3.

5. **The trigger must also enumerate pulsing and divergent inputs.** Both the churn and evidence critiques are adopted here.
   - :1554 counts reading.pulse as a change, and a pulsing input may supersede the due result at any of its values.
   - The conservative self-fed trigger is the coarse trigger under another name, so it is rejected.

6. **The inertial rule.**
   - The reference keeps an equal pending result (:1621-1632), and dueAt resets m_scheduled when a publication falls due (:1167-1169).
   - The shipped text "superseding any publication it has pending" (DEVELOPER_GUIDE.md:1086; plan §2.10) contradicts the code. It is not merely ambiguous.
   - The code's rule is the proper one: the equal result is the same transaction, as in VHDL's inertial delay. So the spec text is fixed.

**Points of the analysis that survive.**
- The tie test is not a tie under the reference's own rule.
- The trigger is coarser than its reason (:1543-1559).
- The order of criteria above.
- T8-6 is rejected (P5.D9's basis).
- T8-5 breaks §2.7.

**T8.**
- The cycled set is the memory publishing in the cycle's pendings (:1644-1653). The repeated state's pending lies inside the cycle, so only loop publications survive the filter (:1660-1664).
- Simplicity cannot decide: both rules are one sentence.
- Drop is uniform with the cycled memory, and §2.9 as shipped already says it ("does not read its pulses again").
- Soundness and precision against a ground truth are not yet decidable. §4.6 skips the whole circuit past 64 rounds (plan line 1095; the evidence critique's correction of the analysis's "skips a branch" is adopted). §4.10's draws are delayed throughout. So no specified oracle can see a trip, and a search judged by them proves nothing.
- The sink-component merge is §4.6's existing rule for a loop's runs (plan line 1091), applied to rounds. It is the natural ground truth, but it is a new oracle definition, so it needs a user ruling.
- Against that truth, drop is plausibly sound: a non-cycled memory did not publish in the cycle, so the merge keeps its level. That is plausible, not proven.
- The analysis's "never more precise" and the termination claim are unrun inferences. The premise that "the reference is not monotone in a pulse" is also not established; the evidence critique notes that a pulsing input takes every value, which is coarser than one level per branch. So none of these is part of the basis.
- The decision is left to the oracle (churn critique adopted). Drop stays as the as-built rule meanwhile because it is the shipped spec text and is uniform, not because it is cheaper.

**Running cost.**
- T8: none beyond today's single pass over pending at a trip.
- P5.7c: per tied slot, two options in a gate's enumeration (the optional event), and memory and loop branches over value sets, up to 3^k instead of 2^k.
- The exact trigger costs kernel evaluations over the subsets of other-cause changes and the values of pulsing and divergent inputs, plus one cone re-evaluation for a self-fed node.
- All of this runs only at exact time coincidences, so it is rare, but it is real cost for plan 6's engine.

#### rejectedOptions
- {"option": "The corrected proposal: search for a separating case; with none found, the simpler rule wins", "why": "Simplicity cannot decide T8, since keep and drop are one sentence each. For P5.7c, separating cases are predicted by reading, and they favour keeping the pulse until P-5 lands. Also, the specified exact oracles cannot contain a trip."}
- {"option": "P-3: drop the tie pulse alone, with an exact trigger", "why": "Unsound by reading. In the spec critique's G = And(N, e) circuit, a flip-flop reads kLow where one order makes a possible rise. P1's latch loses U as a value."}
- {"option": "P-2: drop the pulse on 'unobservable', to come back if a case is found", "why": "It is observable, and on the side of soundness."}
- {"option": "P-4: a plain Unknown with a pulse and no divergent mark", "why": "Coarser still. It loses the covering mark's role across delays."}
- {"option": "T8-1: keep the drop untested 'as the definition'", "why": "A rule no test can fail is unchecked. The T8 mutant survived the cases (LEDGER P5.6, P5.6c)."}
- {"option": "T8 'drop stays either way' (the analysis)", "why": "It commits to the as-built rule before an oracle exists, and rests on unrun claims about precision and termination."}
- {"option": "T8-5: treat loops as cycled (their outputs Unknown)", "why": "It breaks \u00a72.7: a loop's value is its settle, not stored state. It is also redundant."}
- {"option": "T8-6: the trip takes the merge of the reference's own cycle states", "why": "Unsound by P5.D9's basis: a memory node that only pulsed keeps its level at round boundaries while some orders latch the other level."}
- {"option": "A conservative tie trigger for self-fed nodes (any other-cause change)", "why": "It is the coarse trigger again, a cheaper option dressed as proper. The cone re-evaluation is the exact rule."}

#### critiquesAdopted
- Spec critique: P-3 (dropping the tie pulse alone) is unsound. In its gate case, G = And(N, e) goes from U to 0 with no pulse and no mark, while one order takes G from U to 1, a possible rise. Verified by reading :1517-1531, :1723-1846, :514-536 and ReferenceKernels.cpp:154-157; the outcome is not run.
- Evidence and spec critiques: probe P1's truth under §4.10 (Unknown as a value, memory's orders per input) includes U. So HEAD's kUnknown is sound, the analysis's 'outcome A means the pulse costs precision' is inverted, and P1 also depends on P5.6e.
- All three critiques: P-5 (a divergent mark carrying its orders' values, Unknown included) cannot be split from P5.7c. It is §2.8's own text, and the pulse is what makes level branching sound for a tie from an old Unknown.
- Churn critique: the mark-turn pulse (:1806-1812) has the same shape and is decided in the same change. This reopens P5.6c's 'P5's rule survives'.
- Churn and evidence critiques: the exact trigger also enumerates the values of pulsing inputs and the value sets of changing divergent inputs. For a self-fed node it withholds its own publication and re-evaluates its cone; the conservative trigger is a rejected fallback.
- Evidence critique: §2.10's 'superseding any publication it has pending' contradicts the reference (:1621-1632), so it is a spec-code discrepancy, not an ambiguity. The code's rule (an equal pending result kept, as in VHDL's inertial delay) is the one to state.
- Evidence critique: the tie pulse also feeds second-generation ties through :1554, and the exact trigger has to account for that.
- Spec and evidence critiques: T8's §2.9 wording must say the rest land without their pulses with marks kept (withoutPulses(pending, true)), not 'as plain values'.
- All critiques: T8's termination argument borrows P5.D9's basis, which is about the state's hash, and is unrun. It is withheld until probe T1.
- Churn critique: T8 must not commit to the drop in advance. The extended oracle chooses among drop, keep, and 'due loop publications land as a divergent Unknown'.
- Evidence critique: §4.6 skips the whole circuit past 64 rounds. Extending it to take a cycling branch's sink-component merge is a new oracle definition, which needs a user ruling.

#### critiquesRejected
- Spec critique's framing 'keep the tie pulse (P-1)' as a standing answer is narrowed, not adopted: P-1 is only the interim state. The most proper end state removes the pulse once the value-set reading (P-5) replaces it, because the pulse claims motion no order has.
- Churn critique's call to drop the mark-turn pulse now, alongside the tie pulse, is adopted only conditionally. Without value sets it has the same soundness gap as the tie pulse (a reader would lose an order's U), so it goes only after P-5, and only if the probes show it is covered.
- Evidence critique's claim that the analysis's 'not monotone in a pulse' premise is false is not taken as settled either way. Neither monotonicity claim is used as a basis; the oracle decides.

#### rulingsTouched
- P5.D4 (user, 2026-10-16/20: 'a temporal tie publishes its merge'): kept. The merge now carries {old, due}. The exact trigger changes which coincidences are ties, and the tie test's flip-flop reads kLow, which changes what a circuit shows: a user ruling is needed (§4.2).
- §2.8 as shipped ('one value per order'): the reference is brought to it (P-5). This changes what circuits show (both directions: the false rise is removed, U is kept as a value), so a user ruling is needed.
- P5.6c's conclusion that the mark-turn rule (the 'P5 rule') survives: reopened, a user ruling needed if it is dropped.
- §2.10's inertial text: corrected to the reference's rule, which is a spec-text change.
- P5.D9 (user, 2026-10-16: pulses in the state): unchanged. It is no longer cited as T8's termination basis.
- §4.6's 64-round skip: a proposed new oracle definition (sink-component merge for cycling branches), needing a user ruling.
- Review item 7 (proposed: a trip's Unknown is plain; a memory that published a pulse is cycled): unaffected.
- P5.6e and P5.6b: inputs to P1's and T8's verdicts, not changed here.

#### probesNeeded
- G1 (tie pulse, gate path). u is a plain Unknown source. sw is a switch, Not10 = Not(sw) delayed 10, e = And(sw, Not10) with zero delay. N = Or(u, e) delayed 10. G = And(N, e) clocks a D flip-flop, cleared to 0, whose data d is a switch at 0. Set sw at t0 and d=1 at t0+5, then tick to t0+11. Run at HEAD, and with :1569 set to pulse = false. If HEAD reads kUnknown and the mutant kLow, P-3 alone is unsound (and the oracle's finals include U). If both read kUnknown, the trace of :1735/:1801-1838 is wrong.
- P1 (tie pulse, memory path): the analysis's circuit, at HEAD and with :1569 off, judged by P5.13's §4.10 oracle or a scratch every-order enumeration that treats N as {U, 1} and steps referenceMemoryStep. If the finals include U, the pulse cannot go without P-5. If the finals are only 0, P-3's precision claim stands for P1, but G1 still decides soundness. Run it under both readings of P5.6e.
- MT (mark-turn): P1 and G1 with the latch's enable or flip-flop clock taken through Buf(N) or Not(Not(N)). Compare HEAD, :1569 off, and :1569 plus :1812 off. If only the last read kLow and the oracle requires U, the mark-turn pulse cannot go without P-5 either.
- V (value sets): once P-5 is prototyped (a divergent mark carrying {old, due}; gates take the tied cause as an optional set-of-events member; memory and loops branch on the value set), rerun G1, P1, MT and the old tie test with no tie pulse and no mark-turn pulse. Expect Unknown where the oracle's finals include U, and kLow in the old tie test. Then run the full TestReferenceSimulator and the §4.10 draws.
- TR (exact trigger): the old tie test's circuit with the trigger that ties only where some order of the other causes' changes, the pulsing inputs' values and the divergent inputs' value sets supersedes the due result. Expect ties 0, And Inactive at 11 and flip-flop kLow, with the §4.10 oracle agreeing. If the oracle reads the flip-flop as possibly 1, its inertial rule differs from :1625; reconcile that first.
- T1 (T8, targeted): a transparent latch whose data is a zero-delay loop fed by a pulsing gate, so that the repeated state's pending holds a loop pulse. Compare outputs, trips, budgetStops and rounds at HEAD (drop) against a keep mutant and a 'divergent Unknown' mutant. A difference is judged by T3. With no difference, try the two-latch Xor variant.
- T2 (T8, random): §4.6's feedback draw, 1,500 or more seeds, with memory feeding itself through late wiring, on the three trip variants. List and shrink the differences.
- T3 (oracle): extend the exact rounds so that a branch revisiting a state takes its sink component's merge as its outcome, after the user rules on that definition. Run it on T1 and T2. If the reference (drop) is sound and the others equal or coarser, drop is confirmed. If drop is unsound somewhere, reopen the trip rule (review item 7, P5.D9).

#### specChanges
- §2.8: a divergent Unknown carries the values its orders give, Unknown included, and readers take each of them (memory and loops branch over the set; gates take a tied publication as an optional event: happened, due; absent, old). The mark-turn pulse clause is restated or removed according to probe MT/V.
- §2.10: state the inertial rule as built: a result equal to the one pending changes nothing, one equal to the published value drops the pending one, and any other supersedes it at t+d. Replace 'superseding any publication it has pending'.
- §2.10: a tie exists only where some order of the other causes' changes (pulsing inputs at every value, divergent inputs at their value sets) gives the node a result other than the due one, with its own publication withheld. It publishes the merge, divergent and covering, carrying {old, due}. Delete 'or a pulse where the old value was Unknown' only in the same change as the §2.8 value sets.
- §2.9: every publication due at a trip belongs to the cycle. The cycled memory's are replaced by its Unknown; the rest land without their pulses, marks kept, and a pulse that changed its slot's value becomes that change, an event of its publisher. Basis: the trip's meaning and uniformity with the cycled memory. Add the oracle's verdict (T1 to T3) or the recorded negative result; add termination only if T1 shows it.
- §4.6: a branch whose rounds revisit a state takes the merge of its sink component as its outcome (as for a loop's runs) instead of skipping the circuit at 64 rounds; the 2^17-state cap stays. A user ruling is needed.
- §4.4 test list: 'a due result an input change keeps is no tie'; 'a tie from an old Unknown reads both its orders' values'; the G1 and P1 cases.
- §7 and LEDGER: P5.7c settled as above with P-5 folded in; P5.6c's 'P5's rule survives' reopened; new rows for the exact trigger, the §2.10 inertial-text discrepancy, and the §4.6 cycle extension; T8's row points at T1 to T3.

#### codeChanges
- Tests/Common/ReferenceSimulator.cpp:1564-1572: the merge carries {old, due} as a value set. Remove :1569 (pulse = !isLevel(old)) only once readers take value sets; until then it stays.
- ReferenceSimulator.cpp:1704-1854 (evaluateCombinational): a tied slot enters the sets of events as an optional event of its publisher. The mark-turn pulse at :1806-1812 changes per probes MT/V.
- ReferenceSimulator.cpp:1876-1915 (sampleMemory) and the loop settle at ~:2045-2076: branch over each divergent slot's value set (including Unknown), not over levelStatus 0/1.
- ReferenceSimulator.cpp:1543-1559: the exact trigger enumerates subsets of the other causes' changes, the values of pulsing inputs and the value sets of divergent inputs, and re-evaluates a self-fed node's zero-delay cone with its publication withheld.
- ReferenceSimulator.cpp:1656-1658: replace the 'Question for the plan' comment with the §2.9 rule; trip() is unchanged unless T3 rules otherwise.
- The exact rounds (P5.9): cycle detection per branch and the sink component's merge as the outcome. The §4.10 oracle (P5.13) is the judge for G1, P1, MT and TR.
- Plan 6 engine (P5.30b6): the same value sets, trigger and trip rule. Named running cost: per tied slot, 2 options in a gate's enumeration and up to 3^k memory and loop branches, at exact time coincidences only.

#### testsAndMutants
- testATieFromAnOldUnknownCanClockAnEdge (G1): the flip-flop reads kUnknown. Must fail with the tie pulse removed and no value sets (it would read kLow).
- testATieFromAnOldUnknownKeepsUnknownAsAValue (P1, with the expected value set by the oracle): the latch reads kUnknown if the oracle's finals include U. Must fail with level-only branching and no pulse.
- testADueResultAnInputChangeKeepsIsNoTie (the rewrite of testTieFromUnknownPublishesAPulse): ties 0, And Inactive at 11, flip-flop kLow. Must fail with the coarse trigger restored, and with branching over {0,1} instead of {U,0}.
- testATieWhereOneOtherCauseAloneSupersedes: a tie found by a strict subset of causes. Must fail with a trigger checking only the full set.
- testATieByAPulsingInput: a pulsing other-cause input supersedes at one of its values. Must fail with a trigger that ignores pulses.
- A self-fed delayed node through zero-delay gates: its own publication is withheld in the trigger. Must fail with the publication applied.
- Mark-turn: Buf(N) or Not(Not(N)) clocking or enabling memory reads as the oracle requires. Must fail with the mark-turn pulse removed and no value sets.
- T8: testATripReadsNoPulseDueAtIt from T1 or T2, if found. Must fail with trip() keeping the non-cycled pulses. Otherwise the negative result is recorded.
- Extended exact rounds on the feedback draw: no unsound output. Must fail with a trip that stores the cycled memory's last level, and with a trip that drops the non-cycled publications' values too.
- The existing testDelayedPublicationTiedWithAnInputChangeShowsTheirMerge and testTieThePassFindsRunsThePassAgain are rechecked under the exact trigger and the value sets.

#### openRisks
- Every unsoundness trace (G1, P1, MT) is by reading and has not been run. If G1's mutant also reads kUnknown, the path through :1735 or :1801-1838 differs from the trace, and P-3 needs re-judging.
- P-5's exact representation (value sets per slot, and the optional-event reading in gates) is new design. Its interaction with the covering rule (:1870-1874) and with P5.6d's Path reading is unexamined.
- The §4.10 oracle (P5.13) does not exist yet, so the judge for G1, P1, MT and TR is pending.
- P1's verdict depends on P5.6e (memory's orders per input or per cause).
- Which circuits have a loop pulse due at a trip depends on P5.6b (K25), so T8's tests must hold under the ruled reading.
- The sink-component merge as the truth for memory clocking itself is a definition choice; it may itself be contested.

#### dependsOn
- P5.13 (§4.10 exact oracle with delays)
- P5.9 (§4.6 exact rounds) and its proposed cycle extension
- P5.6e (memory's orders per input)
- P5.6b / K25 (loop's event reading)
- P5.6c (mark-turn rule, T8)
- P5.6d (how an Unknown on a way counts)
- P5.25 (covering rule)
- P5.30b6 (plan 6 engine fix)

### P5.6d  changed=True confidence=medium ruling=True

#### finalRecommendation
This needs a user ruling on the model before any probe. P5.6d is not a choice between two ways of reading Path. It shows that the spec as written mixes two models of a zero-delay loop. §2.15 ("inside one, ternary iteration reads it Unknown where it can latch") and §4.6 (the ground truth publishes each settle's outcome only) say that member delays decide only outcomes. §2.5's "each changed slot with its publisher as its cause" (ReferenceSimulator.cpp:2026-2032, 2199) publishes every member as an independent cause, which exposes member skew to readers outside the loop. The result is that a feedback wire that changes no value flips the answer (P1 (i) against (ii)), and a gate-built latch's Q and ~Q race where an element's do not.

Most proper (M2, "zero delay everywhere"):

(1) §2.7 states the model. A zero-delay loop's member delays decide only which states the loop may settle to: every GMW run's sink components, as §4.6 has it. At each event a member moves from its value to its outcome (B). Nothing inside one settle is a step: a hazard that changes no outcome does not pulse, static or dynamic, just as outside a loop. Races still read Unknown and divergent.

(2) A loop slot publishes with the event that moved it as its cause. Slots moved by the same event in every order move together, as a gate inherits its single cause (ReferenceSimulator.cpp:1847-1851) and as a memory node's Q and ~Q share one cause (:2012, :2231). A slot whose mover differs between orders, or that a pulsing input moves, keeps a cause of its own.

(3) One reading of "an Unknown on a way" for every unit. An Unknown that stands for a level is completed, per P5.D22. A standing Unknown is one level for the whole round. An Unknown made by a change is one level until that slot's next change. An output's moves are the most over those completions. This closes the hole where a persisting U→U absorbs moves: Path::step returns on sameValue (:597-599), which affects memory (T flip-flop with T a standing Unknown), gates (Xor of two inputs each made Unknown), and the A-alone tier. It also replaces §2.5's blanket "a third value may pulse" for gates, which is sound but imprecise. Fresh power-on and rebuild Unknowns are not levels and are not completed (§2.4, P5.D19, P5.D26). Path::startingAt(U)'s single move stays.

(4) Past the work limit, the A-alone tier counts a possible move at every event that leaves an excited member Unknown. That is sound, and finer than the fallback's madeUnknown, which stays for the fallback only.

If the user instead rules that member delays are physical (M1), take O3, amended:
- §4.6 is rewritten to publish run trajectories, not merely clarified.
- Its pulse check shares §4.6's GMW search, so it is independent only by implementation.
- Exact runs also remove ternary's spurious static-hazard pulses, for example a member Xor(q, q).
- Point (3) above applies all the same.
- The cost is an exponential run search on live loops in plan 6.

The corrected proposal's "probe first, then rule" is withdrawn: no probe can decide a model. §4.6's oracle encodes M0 and agrees with the one-move answer on (ii). The probes below confirm the inconsistency and validate whichever model is ruled.

#### howItChanged
The corrected proposal ran the probe first and then chose between the one-move reading and the coarse one. This recommendation finds that the real question is a model ruling, and that no probe can settle it: the spec's ground truth (§4.6, verified on the branch oracle) agrees with the one-move answer inside the loop while its per-member causes expose member skew outside it. It recommends M2: member delays decide outcomes only, loop slots take their moving event as cause, and one completion-based reading of an Unknown on a way holds for loops, memory and gates. That last reading also closes U→U holes in memory, gates and the A-alone tier, which neither the proposal nor the analysis caught. It rejects the analysis's O3 except as the answer if the user rules M1.

#### rationale
What was checked against the sources.

(a) §4.6 publishes outcomes only. PLAN_05 §4.6 (lines 1089-1094) settles each step under every GMW run and makes each sink component an outcome and a branch. The branch's oracle does exactly this (verified, git show refs/heads/gpu-canvas:Tests/Unit/Simulation/TestSimulationCore.cpp):
- exactLoopOutcomes returns sink outcomes (~255-262).
- into.moves[member].append(now) runs once per outcome per step (~505-512).
- Each member publishes as cause.node = node (~585-596).
So under the spec's own ground truth, P1 (ii) (Xor of three members inside the loop clocking a T flip-flop) gives Q = 1, the as-built answer. The analysis's claim that the one-move reading is "unsound against the loop's model" holds only against a model in which in-settle transients are visible, and that model is stated nowhere. The churn critique is right. The evidence critique's "§4.6 already publishes trajectories" is wrong: it publishes per-step outcomes. This also explains §3.2's null result (no unsound outputs on 1,500 circuits): the oracle never saw transients inside a settle.

(b) The spec is still inconsistent. Inferred by tracing, needs P1. In (i) the three members publish as three causes, so the outside Xor goes 1→0→1 in every order. The oracle's T flip-flop toggles twice (Q = 0); the reference reads Unknown, which is sound. In (ii) Q = 1, and with no loop (h = VCC) Q = 1. So the inconsistency lives in the per-member cause rule, not in Path. A gate-built NOR latch's Q and ~Q likewise publish as two causes, so an outside Xnor of them pulses. An element's Q and ~Q share one cause (ReferenceSimulator.cpp:2012, 2231, verified).

(c) The spec's stated intent points to M2. Verified text:
- "Zero-delay loop" (§2.7).
- §2.15: a hazard that only some delays produce does not pulse outside a loop, and inside one it reads Unknown "where it can latch", which is an outcome.
- §3.8 counts as a defect of reading A that "through a Not into a loop ... the same change reads Unknown, because A gives the loop's input wires the delays §2.15 leaves out". The probe row cheers "as the same Or does outside a loop".
- REVIEW item 1 B's pro: member delays are kept so that "real races are still found".
- CLAUDE.md lists "No hazards/glitches" as a deliberate omission.
M2 is that intent made uniform. It is invariant under feedback wires that change no value. A gate-built element publishes like the built-in one. It stays sound against the promise as written ("every order of the changes", DEVELOPER_GUIDE.md:1172), because a loop slot's cause is the event that moved it, which keeps the real orders of events. And it costs plan 6 nothing beyond ternary iteration.

M1 (O3) is coherent too. But it makes delays physical inside loops only, while §2.15 ignores them everywhere else. It keeps the boundary discontinuity, overturns §2.15's "where it can latch", §4.6 and the omission, and puts an exponential search into live loops. M2 is not picked because it is cheaper. It is picked because it is the model the spec already states in three places, and the only text it changes is the one clause that contradicts those three.

(d) The analysis missed this, and the spec critique found it. Path::step skips U→U (ReferenceSimulator.cpp:597-599, verified), so an Unknown that persists across steps hides moves. This happens:
- in memory (sampleMemory, withMovingInputs :672-693): a T flip-flop with T at a standing Unknown and clocked twice makes one move under Path, three under the completion T = 1;
- in gates (:1820-1838): Xor(a, b) with a and b each made Unknown by separate causes gives no pulse, but the completion a = b = 1 in order a then b goes 0→1→0;
- in the A-alone tier (:778-787, 889-937; madeUnknown only in the fallback :2134-2166).
Each of these outcomes is inferred and needs P3. The analysis called memory "exact"; it is not. P5.D22's completion reading is the principled fix. The power-on exception keeps §2.4, P5.D19 and P5.D26 (spec critique).

(e) The gate rule's "a third value ... may pulse" (§2.5; code :1824-1830) is a coarse reading of the same question. Under completions, Or(a, b) with a going 0→U and b going 0→1 moves once in every order. Making one reading hold for all units narrows P5.D4's wording, which needs a ruling.

(f) Review item 4's "still sound" is wrong as built (all three critiques and the analysis agree; verified :595-608, :908-929, :2194-2196).

(g) The corrected proposal also points at P5.18 (larger loops) where the checks are §4.6, §4.9 and §4.12 (P5.9, P5.12, P5.16).

#### rulingQuestion
Which loop model should hold?

M2: a zero-delay loop's member delays decide only the states it may settle to. A hazard inside one that changes no outcome does not pulse, as outside. Its slots publish with the event that moved them as their cause, so slots moved together read together. This narrows P5.D4's §2.5 "each changed slot with its publisher as its cause" for loop slots.

M1: member delays are physical. Every transient a run of member delays makes, static or dynamic, may pulse (O3, an exponential run search in plan 6). §4.6 is rewritten to publish run trajectories.

Second, with either model: should one reading of an Unknown on a way hold for every unit? Under it, an Unknown that stands for a level is completed and moves are counted per completion, except fresh power-on and rebuild Unknowns. It replaces §2.5's "a third value may pulse" for gates (P5.D4's wording) and fixes the U→U holes in memory and in the A-alone tier.

#### rejectedOptions
- {"option": "O1 / M0: state the reference's reading as it stands (one move per Path, per-member causes)", "why": "It is the spec's current hybrid. Outside readers see member skew while in-settle transients are hidden, so a feedback wire that changes no value flips Q, and a gate-built Q/~Q races where an element's does not. It keeps the U\u2192U holes and counts static hazards from ternary that \u00a74.6 does not"}
- {"option": "O2: every level A makes Unknown pulses, in every tier", "why": "Sound but imprecise, and needed only for the fallback, which merges every event into one A. Under M2 an exact per-event count exists"}
- {"option": "O3 / M1: exact GMW run search for transients", "why": "Coherent, but it makes member delays physical only inside loops, against \u00a72.15's 'where it can latch', \u00a74.6, \u00a73.8's stated aim and CLAUDE.md's omission. It keeps the loop-boundary discontinuity and costs an exponential search in plan 6. It is the right answer only if the user rules M1"}
- {"option": "O4: a hazard algebra in place of ternary", "why": "It models independent input transients (wire skew), against P5.6b B, and under M2 transients are not counted at all"}
- {"option": "O5: loops publish outcomes only, causes per member kept", "why": "It still lets outside readers see member skew (P1 (i) against (ii)), so it stays inconsistent. M2 is O5 plus the cause fix plus the completion fix"}
- {"option": "O6: GMW-exact loop values and pulses in place of ternary", "why": "It overturns ternary as the loop form (\u00a72.0, \u00a72.7, P5.D22) and merges the oracle with the reference. M2 needs none of that"}
- {"option": "O7: probe first, then choose between O1 and O2", "why": "No probe can settle a model. \u00a74.6's oracle encodes the current hybrid and agrees with O1 on (ii). The proposal also misses the third model, the U\u2192U holes and the cause inconsistency, and P5.18 is the wrong check"}

#### critiquesAdopted
- Churn: §4.6 as written and as built on gpu-canvas publishes sink outcomes per step only (exactLoopOutcomes; moves appended once per outcome per step; cause.node = member), so the oracle gives Q = 1 on P1 (ii). The analysis's 'O1 unsound against the loop's model' is wrong as stated; the question is a model ruling
- Churn: M2 (a zero-delay loop as a unit whose member delays decide outcomes only) is a coherent option the analysis missed. Adopted as the pick, refined so that a loop slot's cause is the event that moved it rather than one cause per loop (one cause per loop is unsound when different events move different members)
- Churn and evidence: O6's independence objection applies equally to O3's pulse check. Under M1 that check is independent only by implementation
- All three: the A-alone tier's hole is real under every model, and review item 4's 'still sound' is wrong
- Spec: memory is not exact under Path. U→U steps hide moves, for example a T flip-flop with a standing Unknown T clocked twice. The same holds for gates (Xor of two inputs each made Unknown). One completion-based reading for every unit
- Spec: fresh power-on and rebuild Unknowns must not be completed (§2.4, P5.D19, P5.D26). Path::startingAt(U)'s single move stays
- Spec: rulings the analysis left out: P5.D4 (§2.5's wording and the per-publisher cause), P5.D11 (the tiers' pulse rule), P5.D19, P5.D26, and P5.D22 as the basis of completion
- Spec and evidence: 'What the Model Promises' is worded over orders of causes, so citing it against O1 on a one-cause case overreaches
- Evidence: ternary loses fanout correlation (a member Xor(q, q) gives 0→U→0, counted as two moves), so the as-built static-hazard pulses can be spurious. M2 removes them; under M1 the run search does
- Evidence: §3.2's null result (no unsound outputs on 1,500 circuits) must be reconciled. It is explained by §4.6 publishing outcomes only
- Evidence: under M1, containment of the runs within A's levels follows by induction from monotone kernels, so it is a lemma, not a literature claim

#### critiquesRejected
- Evidence: '§4.6 already publishes each member's run moves, so only wording needs pinning'. Rejected: verified on the branch oracle, 'every output it moved to' is the sequence of per-step outcomes, never a state inside a settle
- Churn: M2 as 'one cause per loop'. Rejected in that form: with two events moving different members, every order passes through a state where only one has moved, and one joint cause hides that from an outside Xor, which is unsound against the orders of causes. The cause must be the moving event
- Churn: a polynomial transients algebra (O4) as the tier past the limit. Not adopted: under M2 no transient is counted, so the tier needs only the possible-move count, and O4's input-transient model is wire skew, which conflicts with P5.6b B
- Spec: O3+ with O3's run search for loops. The completion principle for gates and memory is adopted; the run search is not, because M2 counts outcomes only
- Analysis: 'one-move is exact for memory nodes'. Rejected (U→U skip, :597-599)
- Analysis: 'P1 outcome A proves O1 unsound'. Rejected: under §4.6's ground truth Q = 1 on (ii) is the oracle's answer; P1 shows the per-member cause inconsistency

#### rulingsTouched
- P5.D4 (user rulings 2026-10-16 and 2026-10-20): §2.5's per-publisher cause narrowed for loop slots, and the gate's 'third value may pulse' replaced by completion counting. User ruling needed
- §2.15 and DEVELOPER_GUIDE.md:1166-1168, part of P5.D4's price: the inside-loop sentence restated as outcome-only. Its numbers are measured again
- P5.6b (open decision 1): M2 presumes reading B
- P5.D11 (2026-10-19): the tiers' pulse rule. The A-alone tier counts possible moves; the fallback keeps madeUnknown
- P5.D19, P5.D26, §2.4: kept. Fresh Unknowns are not completed
- P5.D22: the basis of the completion reading
- Ruling 3 / P5.6e (memory orders per input): kept and compatible
- REVIEW_05 item 4 ('still sound'): refuted
- REVIEW_05 P5.6d proposal and ledger P5.6d's note ('to be stated... checked on P5.18'): withdrawn
- §4.6 / P5.9, P5.16: the oracle's loop publication becomes joint per (loop, step-cause)
- P5.D30: plan 6's engine inherits M2's rules

#### probesNeeded
- P1 (scratch tree under /var/tmp/wiredpanda-scratch, reverted): the three variants (h = VCC; the Xor outside the loop; the Xor inside it) in TestReferenceSimulator, plus a port of gpu-canvas's exactRounds; build, then ./build/test_wiredpanda TestReferenceSimulator <slot>. Expected: reference 1 / Unknown / 1; oracle 1 / 0 / 1. If so, the inconsistency is the per-member cause, as argued. If the oracle gives Unknown or 1 on the outside variant, re-trace how §4.6 publishes before ruling
- P2: an M2 prototype in scratch (Path stepped before→B per event, (loop, event) causes); run the suite and the shipped walks. Count which expectations change and classify each as a delay-only hazard, member skew, or something else. Anything else blocks M2 until explained
- P3: the U→U holes: the memory T flip-flop with a standing Unknown T, the gate Xor of two inputs each made Unknown, and the A-alone tier with three causes (kLoopWorkLimit lowered in scratch only). Expected now: a level downstream, where a completion gives the other level
- P4: P5.9's 1,500 feedback circuits and the §4.12 walks against the joint-cause oracle with the M2 reference: zero unsound; record the imprecise count against as-built
- P5: the cost of per-completion counting for gates and memory on the shipped walks (the distribution of completions per node); plan 6 times it (P5.24)

#### specChanges
- §2.7: state the model: a zero-delay loop's member delays decide only the states it may settle to (every GMW run's sink components, §4.6); at each event a member moves from its value to its outcome (B); a state inside a settle is no step; races read Unknown and divergent
- §2.5: a loop slot's change has, as its cause, the event that moved it; slots moved by the same event in every order move together; a slot whose mover differs between orders, or that a pulsing input moves, has a cause of its own (narrows P5.D4's 'each changed slot with its publisher as its cause' for loops)
- §2.5 gate rule: replace '(a third value, or the old value after the new) it may pulse' with 'where some order moves it twice, counting over the levels its Unknowns stand for' (narrows P5.D4's wording)
- §2.8 first bullet: one reading of an Unknown on a way. An Unknown that stands for a level is completed: a standing Unknown is one level for the round, and one made by a change is one level until that slot's next change. An output moves where its level under a completion changes, and its moves are the most over completions. A fresh node's power-on or rebuild Unknown is not a level (§2.4, P5.D19, P5.D26). Past the work limit, an event that leaves an excited member Unknown may have moved it
- §2.7 tiers: the A-alone tier counts possible moves per event as above; the fallback keeps 'what A makes Unknown pulses'
- §2.15 and DEVELOPER_GUIDE.md:1166-1168: 'Inside one, ternary iteration reads it Unknown where it can latch' becomes 'Inside one, the members' delays decide only where the loop may latch: a race reads Unknown, and a hazard that changes no outcome does not pulse, as outside'. §2.15's price numbers are measured again
- §4.6: a loop's per-step outcome publishes jointly under (the loop, the step's cause), not per member; 'every output it moved to' means the per-step outcomes
- §4.4: the tests listed below; §3.8: record P5.6d's finding and the probes; DEVELOPER_GUIDE mirrored throughout
- If M1 is ruled instead: O3's spec changes as the analysis lists them, plus §4.6 rewritten to publish run trajectories, plus the completion reading and power-on exception above

#### codeChanges
- ReferenceSimulator.cpp LoopIteration::change/settle (766-793): with thenB, step each slot's Path once per event, from the value before the event to B's result; A is not a Path step
- Path (571-624): add a 'may have moved' step for an output that stays Unknown at a step that can move it (ends[l] = max(ends[l], moved(ends[1-l])) for both levels); rewrite its doc comment to the completion reading
- A-alone tier (followOrders with thenB false, 889-937): an event whose A leaves an excited member Unknown takes the may-have-moved step; madeUnknown (2134, 2160-2166) stays for the fallback only
- Memory (sampleMemory 1931-1962, withMovingInputs 672-693): Paths per completion of the node's standing and made Unknowns (stored and inputs), most moves over completions, within §2.2's cap with the may-have-moved step past it; fresh nodes are not completed
- Gate rule (1820-1838): count moves along chains of cause sets per completion of the Unknowns, replacing the third-value clause, within the subset cap
- settleLoop (2026-2032, 2199): track per slot the event that moved it in every order (joined like Paths, else 'mixed'); publish with a cause token for (loop, event), and per slot where it is mixed or moved by a pulsing input. The tie code indexes topology.nodes.at(cause) (1544-1566), so a synthetic cause token needs a node mapping or an explicit skip there (loops have no delay)
- Port §4.6's oracle (gpu-canvas TestSimulationCore.cpp exactRounds) with joint (loop, step-cause) publication as P5.9's oracle

#### testsAndMutants
- testFeedbackThatChangesNoValueChangesNothing: no loop (h = VCC), the Xor outside the loop, the Xor inside it, each clocking a T flip-flop; Q = 1 in all three. Mutant: per-member publisher (2032 as now); the outside variant reads Unknown
- testGateBuiltLatchOutputsMoveTogether: a NOR latch set, Xnor(Q, ~Q) clocking a T flip-flop; it holds, as the SR latch element does. Mutant: per-member causes
- testLoopSlotsMovedByDifferentEventsMayPulseAReader: two causes moving different members; an outside Xor pulses. Mutant: one cause for the whole loop
- testLoopHazardThatChangesNoOutcomeDoesNotPulse: g = And(x, h), n = Not(g), m = Xor(x, n), h = Or(m, VCC), with m clocking a T flip-flop; it toggles once. Mutant: Path stepped at A (as now)
- Keep testLoop race cases (latch released from S = R = 1, the members' race) at Unknown. Mutant: B outcome merged without the divergent mark
- testStandingUnknownMayHideMovesInMemory: T flip-flop with T a standing Unknown, a clock Xor of three rising causes, a preset; the downstream T flip-flop reads Unknown. Mutant: the U→U skip (597-599)
- testGateUnknownsCountedPerCompletion: Xor(a, b) with a and b each made Unknown by separate causes pulses; Or(a, b) with a going 0→U and b going 0→1 does not. Mutants: the U→U skip; the third-value clause restored
- testALoneTierCountsMovesWithinUnknown: three causes into a loop past the work limit; m pulses. Mutant: no may-have-moved step (as now)
- testPowerOnLatchFabricatesNoPulse: a gate-built latch new at power-on or at a rebuild clocks nothing. Mutant: fresh Unknowns completed
- §4.6 oracle with joint loop causes over P5.9's draws and the §4.12 walks: zero unsound. Mutant: per-member causes in the reference; the oracle must flag. If no draw flags, bias the generator toward member Xors clocking memory and record it
- Rerun TestReferenceSimulator 917-1075, 1151-1300, 1413-1506 and the L1 to L10 mutants. Every changed expectation must trace to a delay-only hazard or a member-skew publication

#### openRisks
- M2 against M1 is a model call; confidence is medium. If the user wants gate-built constructions to show real hazard glitches inside loops, M1 is the coherent alternative, at exponential live cost
- M2 presumes P5.6b reading B (inputs together). Under reading A, input-wire skew contradicts the zero-delay premise
- Cause tokens for (loop, event) touch the tie code (1544-1566), which indexes nodes by cause, and temporal mode (plan 7)
- Per-completion counting multiplies gate and memory work by up to 2^u; it needs a cap and a coarse rule past it, timed in plan 6
- The P1 to P3 outcomes are inferred from reading code and are not run

#### dependsOn
- P5.6b
- P5.6e
- P5.9
- P5.16
- P5.18
- P5.24
- REVIEW_05 item 4

### P5.43  changed=True confidence=high ruling=True

#### finalRecommendation
Take option B and widen it into B+. Rule: every view of a value shows the value its net reads, and nothing at the element or port level overrides it.

1. Delete Element::isValid (App/Element/Element.cpp:847-867, Element.h:449-450) and its pinning test (TestElement.cpp:413-430). Simulation::updatePlaying (Simulation.cpp:315) becomes `inputs().constFirst()->status() == Status::Active`. That change is neutral for every state the app can reach.

2. Split InputPort's conflated validity. Port::isValid exists only to feed Element::isValid and Port's own setters (grep: Port.h:133/296/328, Port.cpp:124/367/391), so delete it. Replace it on InputPort with:
   - hasConflict(): more than one wire. The port reads and shows Error (§2.2).
   - missingRequired(): no wire and the port is required. The port reads and shows its default, as every unconnected input does (§2.2, §2.16 last bullet, P5.31a). It is reported by W2, never by the Error tag (§2.0: Error is a driver conflict).
   The constructor (Port.cpp:367), InputPort::setStatus (Port.cpp:391), revalidateStatus (Port.cpp:119-140) and setRequired (Port.cpp:248-260) change to match.

3. New, from the critiques, and verified. Fix ICLoader in the same change. Every port default is declared, never copied from a displayed status. An IC boundary pin's default comes from §2.13's rule, the same as the reference's openPinLevel (ReferenceNetlist.cpp:44-67): a switch's saved level, a released button, a rotary's position, and Unknown for a clock.
   - Today ICLoader.cpp:606-609 leaves a clock's proxy Node required (Node.cpp:63), so its stored status is Error (Port.cpp:391).
   - ICLoader.cpp:677 then copies that Error into the IC pin's default.
   - The engine reads that default for an open pin (ElementSimState.cpp:63-65) and pushes it inside (ICSimulation.cpp:60-67).
   - So master's value for an open IC clock pin is Error, not P5.D17's Unknown. This is a value defect, not only a display one.
   - B's setter split alone would turn it into the clock's load-time level, which is worse.
   - Plan 6 §2.13 already deletes "the loader's copies of a live status into an IC's pins" (PLAN_06 line 359-360). Master runs until then, and P5.30b6 compares it against the reference, so the fix belongs in plan 5 too.

4. State the display rule in the spec on nets, not wire counts. It covers all three multi-driver nets of §2.2. An Rx's input is hidden (Node.cpp visible = !receives), so the two wireless conflicts show at the Rx's output, which the engine drives (Simulation.cpp updatePort(OutputPort*)). Whether master's engine gives Error there is P5.30b6's differential check.

5. Give plan 6 a row extending P6.D1 to input ports. An input port shows the resolved input slot the runner publishes: the Error constant for a conflict, the default constant for an open input. At the switch, Connection's end-port pushes (Connection.cpp:83-94, 204-223) and the setter's conflict branch are deleted. Then §2.2's rule exists once, in the netlist, not in two copies that happen to match.

6. Number the multi-driver warning W4 (§2.2 says "warns once" but P5.D28/P5.37 list only W1-W3), and state W2's scope: the top level and each IC definition, never an IC's boundary proxies.

7. User rulings needed:
   (a) Confirm removing the long-standing red "required but unconnected" port. This is UX, not a plan 5 ruling.
   (b) One in-app presentation for all warnings W1-W4 under P5.37: anchored on the canvas at the port or node, in a channel distinct from the four value colours, plus the warning list. This replaces the analysis's W2-only choice between B and B'. My recommendation is that canvas-anchored channel for the static warnings (W2-W4) and the list for all of them.

No existing semantic ruling is overturned. P5.43a's done test (TestAudioElementHelpers.h:56-64) contradicts §2.16 and changes.

#### howItChanged
Against the corrected proposal:
- The mechanism is reversed. InputPort's 'invalid gives Error' is the defect: it is split into conflict (Error) and missing wire (default).
- Element::isValid is deleted as dead code, not reinterpreted.
- New against the analysis: the ICLoader default copy is fixed, because the conflated Error reaches master's VALUE for open IC clock pins.
- A plan 6 row derives input-port display from the resolved slot.
- One warning-presentation ruling for W1 to W4 replaces the W2-only choice.
- W4 is numbered and W2's scope inside ICs is stated.
- The list of affected tests is wider: direct port isValid callers and MCP.

#### rationale
I re-read every point where the analysis and the critiques disagree. Each is marked verified (read) or inferred (not run).

**Why the corrected proposal (option A) is wrong (verified)**
- InputPort::isValid (Port.cpp:406-411) is false in two cases: two or more wires, and a required port with no wire.
- The constructor (Port.cpp:367), setStatus (Port.cpp:391) and revalidateStatus (Port.cpp:124-127) store Error in both cases.
- The engine (ElementSimState.cpp:58-66) and the reference (ReferenceNetlist.cpp:277-283) read Error only for more than one wire. With no wire they read the default.
- §2.2 and §2.16 (PLAN lines 141-146, 360-361) say an unconnected input reads its default.
- So "setStatus stores Error for an invalid port" is the defect itself, not the mechanism for a fix.
- The red required port leaks into other views:
  - the audio mark (Element.cpp:636-642), pinned at Error by TestAudioElementHelpers.h:62-63;
  - Dolphin rows (WaveformSimulator.cpp:140);
  - the master TraceEngine;
  - MCP get_output_value (ElementHandler.cpp:703-705);
  - the IC clock pin (TestComponents.cpp:57).

**Element::isValid is dead in practice (verified)**
- Its only caller is updatePlaying (Simulation.cpp:312-316).
- That function only reaches elements with ParamId::Playing, which are Buzzer and AudioBox, and neither has outputs.
- So its downstream colouring never runs in the app.
- Port::isValid has no callers outside Port and Element::isValid (grep of App and MCP/Server). It can go entirely. The tests that call it directly are rewritten: TestPort.cpp:241-250, TestConnections.cpp:236-354, TestWirelessNode.cpp:461.

**Churn, spec and evidence critiques on the IC pin: adopted (each link read; the result for a given file is inferred)**
- ICLoader.cpp:606 leaves Wired true for a Clock's proxy, so Node.cpp:63 makes the proxy's input required.
- ICLoader.cpp:607-608 then runs setDefaultStatus and setStatus. Because the port is required and has no wire, Port.cpp:391 stores Error as its status.
- ICLoader.cpp:676-678 copies that status() into the IC pin's default and status.
- The engine reads the pin's default when nothing is wired (ElementSimState.cpp:63-65) and pushes it into the proxy (ICSimulation.cpp:60-67).
- So master's VALUE for an open IC clock pin is Error. §2.13 and P5.D17 say Unknown.
- PLAN §1 (line 74-76) already records that this pin's default is Error in plan 1's scene goldens. K16/P5.4c fixed this only in the reference.
- Under B's setter split alone, the pin's default would become the clock's output status at load, which is a level. That is unsound.
- Plan 6 §2.13 already deletes the loader's copies at the switch (PLAN_06 line 359-360). So fixing it now in ICLoader is consistent with the plan, not new direction.
- The analysis treated the pin as a display case and only reworded a comment. That was the material miss, and it moves this from a display fix to a value fix in P5.30b6's scope.

**Churn critique: derive the display instead of keeping two copies of the rule: adopted**
- Today an input port's display comes from Simulation::updatePort(InputPort*), which reads the first wire only (Simulation.cpp:292-305), plus Connection pushes into the end port (Connection.cpp:83-94, 204-223).
- The engine resolves the same input separately (ElementSimState.cpp). B keeps a setter branch to make these two agree.
- Plan 6's P6.D1 says output ports show what the runner publishes (PLAN_06 line 355-356) but says nothing about input ports.
- The most proper end state publishes the resolved input slot to input ports too, with one copy of the rule. That needs a plan 6 row.
- B's setter split is still needed now: master runs until the switch, and P5.30b6's differential and the TraceEngine read these ports.

**Spec critique on wireless conflicts: adopted, in a narrower form**
- The hidden Rx input means a wireless conflict appears at the Rx's output, which follows the engine.
- So the spec bullet is stated per net. hasConflict() is only the wired case of the port display, and master's engine agreement on the wireless cases is P5.30b6's check.

**Warnings: adopted**
- W1 to W3 and the multi-driver warning have no in-app presentation yet (P5.37 is todo).
- Ruling on a canvas cue for W2 alone would be the staged option. One presentation ruling for all warnings is more proper.

**Smaller corrections: adopted**
- The test with "an Active default on an audio input" pins an unreachable state. Replace it with "two Active drivers do not play" (reachable, and its mutant reads the first wire).
- Add tests for MCP get_output_value and for the direct port isValid callers.
- DEVELOPER_GUIDE.md:694 and 811-817 still describe the deleted simUpdateInputsAllowUnknown "fails" path, against §2.0.

**Running cost (named, not hidden)**
- Per frame: neutral or slightly lower. updatePlaying loses an all_of and a debug log; setStatus keeps an O(1) size check.
- W2 and W4 run once per build, O(ports).
- Plan 6's input-slot publishing reads one more array entry per input port per publish. That replaces today's per-wire pushes, so it is about the same.
- The ICLoader change is load-time only.

#### rejectedOptions
- {"option": "A. The corrected proposal as written (setStatus stores Error for an invalid port)", "why": "'Invalid' includes a required port with no wire (Port.cpp:406-411), so this shows the Error tag where \u00a72.2, \u00a72.16 and P5.D17 give the default. It leaves the audio mark, Dolphin, the trace, MCP and the IC pin wrong"}
- {"option": "B as written by the analysis (setter split, ICLoader comment only)", "why": "It leaves ICLoader copying a displayed status into the IC pin's default. Master's open-clock-pin value stays Error, or becomes the clock's load-time level after the split, against \u00a72.13 and P5.D17"}
- {"option": "B' (W2 only in the warning list) and B (W2-only port cue)", "why": "Both rule on W2's presentation alone. The proper ruling is one presentation for all warnings W1 to W4 under P5.37"}
- {"option": "C. An unconnected required input reads Error", "why": "It overturns P5.D22, P5.D17 and P5.31a's correction of \u00a72.16, and makes Error mean 'no driver' as well as a conflict (\u00a72.0, P5.28)"}
- {"option": "D. An invalid element outputs Error as a whole", "why": "It contradicts \u00a72.0's 'no node fails as a whole' and P5.32's removal of shouldFail, and it breaks testInvalidInputIsReadBothWays"}
- {"option": "E. A display-only override on downstream wires", "why": "The display would disagree with the value the next node reads, and the override is dead anyway: its only caller handles output-less elements (Simulation.cpp:312-316)"}
- {"option": "F. Paint a conflicting input's incoming wires Error", "why": "A wire is its driver's fan-out (Port.cpp:431-444). \u00a72.2 puts the conflict at the input, and the reference gives the driver's other fan-out its level"}

#### critiquesAdopted
- Churn/spec/evidence: B misses that ICLoader copies the required clock proxy's Error status into the IC pin's default (ICLoader.cpp:606-608, 676-678; Node.cpp:63; Port.cpp:391), so master's engine reads an open IC clock pin's VALUE as Error (ElementSimState.cpp:63-65, ICSimulation.cpp:60-67). B's setter split alone would turn it into the clock's load-time level. ICLoader must declare defaults by §2.13's rule (openPinLevel), not copy displayed statuses
- Churn: the display and the value agree only because two copies of §2.2's rule match (Simulation.cpp:292-305 first wire, Connection.cpp end-port pushes, ElementSimState). Plan 6 gets a row so that P6.D1 publishes resolved input slots to input ports, and the pushes and the setter branch are deleted at the switch
- Churn/spec: rule once on the in-app presentation of all warnings (W1 to W4) under P5.37, not on W2 alone
- Spec: the display rule is stated per net and covers the three multi-driver nets of §2.2. Wireless conflicts show at the Rx's output (its input is hidden), which follows the engine and is checked by P5.30b6
- Spec: state W2's scope inside ICs and exclude the boundary proxies
- Spec/evidence: MCP get_output_value (ElementHandler.cpp:703-705) also reads the conflated Error; pin it with a test
- Spec: DEVELOPER_GUIDE.md:694 and 811-817 describe a deleted required-input failure path that contradicts §2.0 and P5.D22
- Evidence: direct callers of port isValid in TestPort.cpp:241-250, TestConnections.cpp:236-354 and TestWirelessNode.cpp:461 are rewritten. Port::isValid has no other App caller, so it is deleted rather than kept
- Churn/evidence: the 'Active default on an audio input' test pins an unreachable state. Use the reachable 'two Active drivers do not play' test instead

#### critiquesRejected
- Spec critique's implication that the port display must itself resolve wireless conflicts in plan 5: rejected. An Rx's input port is invisible (Node.cpp: visible = !receives), and a label on two Tx has no input port. The visible value is the Rx's output, which Simulation::updatePort(OutputPort*) takes from the engine. So the right fix is the engine's conformity (P5.30b6, plan 6), not a port-local wireless check, which would add a third copy of the rule

#### rulingsTouched
- P5.D22 (unconnected input reads its default): upheld and extended to the display
- P5.D17 / §2.13 (open IC pin reads the inner level, a clock pin Unknown): upheld, and now enforced in the app's loader as well as the reference
- P5.28 / P5.36 (Error is the tag of a driver conflict): upheld; the display stops tagging a missing wire
- P5.D28 / P5.D34 / P5.37 (W1-W3): upheld. W4 is numbered for §2.2's stated multi-driver warning (bookkeeping). The in-app presentation of all warnings needs one user ruling
- P5.D37 / P5.43a: the ruling is upheld; its done test (TestAudioElementHelpers.h:56-64) contradicts §2.16 and changes. P5.43a's row should note it
- The app's red 'required but unconnected' port is long-standing UX, not a plan 5 ruling. Removing it needs the user's confirmation
- P6.D1 (plan 6): extended to input ports. This is a new row in plan 6, not an overturn

#### probesNeeded
- P1 (decides the ICLoader scope; inferred, not run): build all targets (debug), then in a throwaway test load an IC whose inner clock is saved On, leave its clock pin open, and print ic->inputPort(k)->defaultValue(), its status, and the IC's outputs after one Simulation::update(). Compare with ReferenceSimulator. Error on HEAD confirms master's value defect. Repeat with only the setter split applied: a level (Active/Inactive) confirms that the split alone is unsound. Unknown only with ICLoader fixed confirms B+
- P2: compare TraceEngine observed() with ReferenceSimulator::observed() for an unconnected Buzzer and AudioBox on HEAD. Expected: master Error, reference Unknown. If they agree, find the writer that resets the port before changing setStatus
- P3: with B+ applied on a scratch branch, run the rendering and scene snapshot tests without GENERATE_EXPECTED_SNAPSHOTS and list the goldens that move. Expected: only goldens showing required unconnected ports, unconnected audio elements, or IC clock pins (PLAN §1 notes plan 1's scene goldens hold an Error clock-pin default). Anything else moving means another reader of the conflated Error
- P4: scan Examples/ and the exercise fixtures for required inputs left open, to weigh the warning-presentation ruling
- P5: check whether master's engine gives Error for an Rx with a wire and for a label on two Tx (part of P5.30b6's differential). If not, it is an engine defect for P5.30b6, not a port-display one

#### specChanges
- §2.16 and DEVELOPER_GUIDE 'What the Outputs Show': every view of a value (port colour, wire, an output's picture and mark, a BeWavedDolphin row, MCP's read, an export) shows the value its net reads. No element and no port overrides it. An input with two drivers reads Error; the rest follows the kernels and the tag rule. A wire shows its driver. Wireless conflicts show at the Rx's output
- §2.16: a required input left unconnected shows its default, like any unconnected input. A missing wire is reported by W2, never by the Error tag
- §2.2 and P5.D28/P5.37: number the multi-driver warning W4 (two wires into one input, a label on more than one Tx in a scope, an Rx a wire also reaches), raised statically once per build. State W2's scope: the top level and each IC definition's own open required inputs, never an IC's boundary proxies
- §2.13: an IC pin's default is declared from the inner input element (a switch's level, a released button, a rotary's position, Unknown for a clock), never copied from a port's status. The app's loader follows the same reading as the reference's P5.4c
- §3.4 'Not covered': replace the P5.43 paragraph. Element::isValid's colouring is dead (its only caller handles output-less elements). The real gap is InputPort conflating a conflict with a missing wire, and the loader copying that conflated status into IC pin defaults (a value defect for open clock pins). Fix the line drift: Element.cpp:839 is now 847
- §7 and P5.37: one presentation ruling for warnings W1 to W4 (a canvas anchor apart from the four value colours, plus the warning list)
- DEVELOPER_GUIDE.md:694, 811-817: remove the description of simUpdateInputsAllowUnknown and the required-input failure path (§2.0, P5.D22). Restate the 'Ports and Connections' InputPort line and Port.h:276-280's class doc as the conflict / missing-wire split
- PLAN_06: add a row extending P6.D1. Input ports show the resolved input slot the runner publishes; Connection's end-port pushes and InputPort's conflict branch are deleted at the switch

#### codeChanges
- App/Element/Element.cpp:847-867, Element.h:449-450: delete Element::isValid
- App/Simulation/Simulation.cpp:315: `const bool playing = element->inputs().constFirst()->status() == Status::Active;` Update Simulation.h's doc ('while it is valid')
- App/Wiring/Port.h:133/296/328, Port.cpp: delete Port::isValid and its overrides. Add InputPort::hasConflict() (connections().size() > 1) and InputPort::missingRequired() (connections().isEmpty() && isRequired())
- Port.cpp:367: a fresh input port's status is its default, not Error
- Port.cpp:391: store Error only when hasConflict(), else the given status
- Port.cpp:119-140 revalidateStatus: a conflict gives Error, no wire gives the default (required or not), one wire re-syncs from it. Port.cpp:248-260 setRequired no longer changes the value, only W2's cue
- App/Element/ICLoader.cpp:606-609 and 676-678: stop copying srcPort->status() and the proxy's status() into defaults. Set the IC pin's default (and the proxy's) from §2.13's rule: an InputSwitch's isOn, a button Inactive, a rotary's currentPort, Unknown for a Clock. Requiredness is still copied for W2. Reword the comment at 674-675
- W2 and W4 in the app (P5.37): computed once per build, IC boundary proxies excluded. The presentation is as ruled
- Plan 6 (new row): the runner publishes resolved input slots to input ports. Delete Connection.cpp:83-94 and 204-223's end-port pushes and InputPort's conflict branch at the switch

#### testsAndMutants
- Delete TestElement.cpp:413-430. New master test: an AND with one two-driver input and the other input Inactive reads Inactive on its output port and wire; with the other input Active it reads Error. Mutant: a whole-element Error override in updatePort(OutputPort*); the Inactive case must fail
- TestConnectionValidity.cpp:37, 94, 208-226: a required unconnected port reads its default (Unknown), and missingRequired() is asserted. Mutants: Error restored in the constructor, then in setStatus, then in revalidateStatus, each separately; each must fail a row
- TestPort.cpp:241-250, TestConnections.cpp:236-354, TestWirelessNode.cpp:461: rewrite onto hasConflict()/missingRequired()
- TestAudioElementHelpers.h:56-64: an unconnected Buzzer or AudioBox reads port Unknown and mark Unknown. Mutant: the missing-wire branch back to Error; must fail for both types
- TestComponents.cpp:57 plus a new differential: an IC whose inner clock is saved On, and one saved Off, with the clock pin open. ic->inputPort(k)->defaultValue(), the port status and the IC's outputs equal ReferenceSimulator's (Unknown pin). Also an open switch pin reads the switch's saved level. Mutant: ICLoader's copy of the proxy status put back; must fail (Error), and with only the setter split applied, must fail (saved level)
- Keep TestConnections::testInvalidPortStatus (440-473) and TestLed (260-277): two wires read Error. Mutant: drop the hasConflict branch
- New: updatePlaying with two Active drivers does not play. Mutant: read the first wire's driver instead of the port status
- New differential: master TraceEngine observed() equals ReferenceSimulator::observed() for an unconnected Buzzer, an unconnected AudioBox and an IC with an open clock pin
- New: Dolphin row of an unconnected Buzzer reads Unknown ('x'), not 'E'; MCP get_output_value on it reports Unknown. Mutant: missing-wire Error put back
- W2 and W4 (reference and app): each raised once per build, W2 not for optional inputs and not for IC proxies; W4 for two wires, a duplicated Tx label and an Rx with a wire. Mutants: raise per tick, raise for an optional input, flag a proxy, drop the warning
- If the warning presentation is ruled: a required unconnected port draws differently from an optional unconnected one with the same default, and differently from Error, in both themes. Mutants: cue not drawn; cue drawn with the Error pen

#### openRisks
- The exact pin value for a given IC file is inferred from the call order, not run (probe P1)
- Rendering and scene goldens that move are unknown until P3. PLAN §1 says plan 1's scene goldens hold an Error clock-pin default, so those move
- Without a ruled warning presentation, students lose the red 'forgot a wire' cue in the meantime
- Whether master's engine gives Error for wireless conflicts is unverified (P5)
- Nested ICs: loadBoundaryPorts repeats per level, so the declared default must also hold through nesting. Test with a nested IC

#### dependsOn
- P5.37 (warnings W1-W3; W4 added; the presentation ruling)
- P5.43a / P5.43b (§2.16 outputs; the audio test changes)
- P5.4c / K16 (the reference's openPinLevel; the app's loader follows it)
- P5.30b6 (the app's engine fixed against the reference; open IC pin value, wireless conflicts)
- P5.31a (§2.16 correction: unconnected reads default)
- PLAN_06 P6.D1 and §2.13 'the switch' (input-slot publishing; loader copies deleted)

### P5.13a  changed=True confidence=medium ruling=True

#### finalRecommendation
Adopt the analysis's O4 (split the gpu-canvas evidence by claim), amended by all three critiques. The most proper handling has six parts.

(1) PROVENANCE. Copy two records verbatim onto 05-semantics, each under a status header:
- the doc from b28bb61ad;
- the delayed-oracle section of 58636e047's .claude/ADVERSARIAL_memory_edges_and_combiner.md (about lines 1033-1140). It holds the delayed draw's seed 20261023 and its configuration, the decodes of #880 and #449, the tie case #496, the WP_UNKNOWN_MOVES prototype and why it was rejected, and the delayed7 table.

The header states:
- measured on gpu-canvas at 58636e047; 0a131da3a in the doc is the same tree, f83308347;
- the probe patch and every scratch log are lost (oracle_delays, decode and delayed7 hold 0 files);
- the draw generator's Or-buffer option is lost, so the figures 7, 180 and 284 are history and cannot be compared with any run here.

§4.10, P5.D21, §7, the evidence table and the ledger then cite these files, not hashes. No gpu-canvas count may appear as a target.

(2) NEEDED: re-establish it on this branch now, not after P5.13.
- The existing minimal test, plus a new test in #449's shape. Do not call it '#449': its delays and inverter wiring are not recorded.
- Its non-tie delay cases (16 and 48 ns) are separate from a labelled 80 ns case, where the T+80 tie merge (ReferenceSimulator.cpp:1543-1572) sets the mark itself.
- Each case is mutated against what it actually pins: the clock rule at 1876-1879 for all; gate covering at 1808 and schedule covering at 1632 where no tie fires; the tie merge at 80 ns.
- Correct the false provenance at TestReferenceSimulator.cpp:2009 ('The traced circuit of the exact oracle with delays'; it is a Not/Xnor analog) and in ledger P5.25a ('the probe's traced circuit').
- Write the hand argument into §2.10.

(3) SUFFICIENCY: open it now as its own ledger row; it cannot be inherited from P5.25's 'done'. Probe it on this branch with hand-traced circuits, not only P5.13's draws. The draws showed the defect in only 2 of 1,500 circuits, so they are weak evidence; they stay as P5.13's confirming gate. Concrete leads, all traced by reading the code, none run:
- (a) #880's decoded shape. A NOR latch at power-on U, raced, read through a delayed Or of itself, clocks an SR flip-flop. Three things in the code point to a hole: the loop publishes a tag-turn pulse (2193-2201); schedule() returns early on U to U and drops the mark (1625-1630); the clock rule needs isLevel(state.last.at(1)) (1877).
- (b) A single-cause later edge. The in-tree raced latch drives XNOR(Not16(q), Not100(q)) as the clock of a D flip-flop whose D = Or50(q, q). At +16 the rule fires while D is still 0, so Q holds 0. At +50 D goes to a covering U, but the clock goes U to U, so there is no edge. At +100 XNOR(U, U) stays U, with no event (1839-1842). The reference gives Q = 0. In the set world the clock falls at 16, D is 1 by 50 and the clock rises at 100, so Q = 1. Exact: {0, 1}.
- (c) The critiques' variants, which add a second cause (D toggled, or a clear released, between the edges). These test scope, not the rule.

If (a) or (b) reads a level where the trace gives {0, 1}, the rule as built is insufficient. P5.D21's wording and review (e)'s 'as built: exactly what the rule needs' then go back to the user. The leading candidate to put to the user is the cross-instant form of §2.8's divergent reading: a covering Unknown is read at its levels while its slot stays Unknown. Gates and delayed nodes then publish a pulse where some levels move them, and memory and loops branch on its levels. This is what the ADVERSARIAL doc's own conclusion asks for ('an Unknown merged from orders that disagree told apart from an Unknown that is one value in every order'). It must be weighed against the rejected WP_UNKNOWN_MOVES record, which fabricated moves, was unsound, and ran 223 s against 39 s, and its cost must be measured.

(4) GROUND TRUTH: user ruling needed. §4.10 defines P5.13's oracle as 'each instant starts from four-state values, as §2.8 says'. That oracle cannot see #449 at all, and it contradicts the per-branch probe on which P5.D21 rests. The most proper definition: per-world truth over every instant that follows from one tick's causes until quiescence; four-state values only where a new tick of causes begins. It reconciles P5.D21 with §2.15's model and keeps §2.3/§2.8's Verilog rule ('Unknown both times, no rise') for later independent causes. §2.8's 'from one instant to the next an Unknown is a value', §4.10 and P5.13 are rewritten to match.

(5) PRECISION. P5.13 reports a per-seed count of outputs read Unknown where every final holds one level, and pins it as a golden only after the rule's final shape is ruled. The over-broad rule (every level-to-Unknown clock may rise) is already caught by testOneCauseTakingAClockFromActiveToUnknownHolds (TestReferenceSimulator.cpp:395-425), to be confirmed by a mutant run. The golden is a regression record, not the only guard.

(6) COST, stated honestly.
- m_covering is cleared only at power-on and rebuild (1025, 1285), not at an instant's end (1511 clears only m_divergent).
- The gate enumeration (1789-1799, up to 2^k with k ≤ 11) and the clock rule have no mode guard.
- So the mark costs plan 6's engine state and evaluations in functional mode too, not only in temporal mode. In functional mode the rule's pulse also replaces memory's per-level branching on a divergent clock. That is inferred to cost precision there, not soundness.

Close P5.13a with the copies and these rewrites. P5.13's row drops '7 unsound outputs ... as on the branch's probe' and '180 and 284 on the branch', and gains the pinned circuits, an oracle self-check (the #449-shaped circuit's finals hold {0, 1}) and the sufficiency gate. §7's stale 'P5.25a, not built' and P5.25a's 'todo' are updated: the mark is built, in ebb2393f5.

#### howItChanged
The corrected proposal's 're-run the figures here' is impossible: the circuits are lost and the generator changed. It also waits on P5.13 for 'needed' and ignores sufficiency. I kept the analysis's split by claim, with five amendments:
- Provenance now includes the surviving ADVERSARIAL record, which the analysis missed.
- Sufficiency is probed now, using #880's decode and a single-cause later-edge trace, rather than left to P5.13's draws.
- The §4.10 against P5.D21 ground-truth contradiction is raised as a user ruling.
- The precision golden is demoted to a regression record pinned after the rule is final, since an existing test catches the over-broad rule.
- The cost is corrected to cover functional mode.

#### rationale
I checked against the sources, read-only, every point where the analysis and the critiques disagree.

Verified facts:
- b28bb61ad's doc says the probe ran with no covering rule ('The candidate, to be weighed in plan 5'). #880 is 'Not traced by hand' there.
- 58636e047's ADVERSARIAL doc (line 1039 and following) does hold the delayed draw's seed 20261023 and its configuration, and decodes #880: 'the delayed Or, from U to U, publishes nothing ... The one tick keeps the clock at U (kept, no rise) and Q at 0'. It also decodes #449 as 'a pending level replaced by U', and records why WP_UNKNOWN_MOVES was rejected. That doc is absent at HEAD.
- The analysis's 'seeds appear in neither tree' and '#880 was never traced' are therefore wrong: its grep was limited to Tests/. Its main point stands: the generator option and the patch are lost, and §4.7 describes the delayed draw, but no exact redraw is possible.
- The scratch directories oracle_delays, decode and delayed7 exist with 0 files. exact_oracle_delays.patch is gone.

Why 're-run the figures' (the corrected proposal) is not proper:
- The circuits cannot be redrawn.
- The figures measured gpu-canvas's core and its older reference.
- §4.10 makes a count a criterion that a correct implementation need not hit.

Why sufficiency must be probed now and not left to P5.13:
- ReferenceSimulator.cpp:1876-1879 pulses only on a level-to-Unknown transition (isLevel(state.last.at(1))).
- schedule() at 1625-1630 returns before refreshing the mark on an unchanged result.
- A gate that keeps its Unknown with no pulsing input is no event (1839-1842).
- So a later per-world edge on a clock that stays Unknown is invisible. My single-cause trace (b) and #880's decode both point to unsoundness with the rule on. These are hand traces and need runs.
- Deferring to random draws that found the need in 2 of 1,500 circuits would be the staged option the user rejects. This also means review (e)'s 'exactly what the rule needs' (REVIEW_05:321-340) is unsupported.

The ground-truth contradiction is verified textually:
- §4.10 (line 1151) says 'each instant starts from four-state values, as §2.8 says'.
- The probe's method carries branches ('Instants follow in time order in every branch') and is the only way #449 gives {0, 1}.
- P5.D21 (§6) rests on that probe.
- One of the two must give, and that is the user's to rule. Per-world truth over one tick's consequences is the most proper choice: it is what the covering rule means, and it keeps §2.15's tick-of-causes model and §2.3's deliberate no-rise rule for new causes.

Other verified points:
- The over-broad mutant: testOneCauseTakingAClockFromActiveToUnknownHolds asserts the D flip-flop holds kLow when an Or takes its clock from Active to U through an open Unknown. Dropping the divergent/covering condition would pulse it, with D = Vcc. So the golden is not the only catch, though the outcome is inferred.
- The cost claim 'temporal mode only' is wrong: m_covering survives instants (1511 against 1025 and 1285), and the gate enumeration is unconditional (1789-1799).

#### rejectedOptions
- {"option": "O1: copy the doc and keep 7/180/284 as targets", "why": "The draws and the probe are lost and the generator changed, and the figures measured gpu-canvas's core and older reference. A count would become a criterion that no valid run here is known to give."}
- {"option": "O2: the corrected proposal (re-run the figures when P5.13 is built)", "why": "The re-run is impossible as stated. It stages 'needed' behind blocked P5.9 and P5.10 when on-branch counterexamples exist. It misses that sufficiency is unproven, with concrete leads, and it misses the \u00a74.10 against P5.D21 ground-truth contradiction."}
- {"option": "O3: rebuild the gpu-canvas probe at tree f83308347", "why": "The generator option and the probe are lost, so it cannot redraw the same circuits, and it would measure superseded code"}
- {"option": "O5: drop all gpu-canvas evidence", "why": "It hides the basis of the user's 2026-10-21 'yes' and loses #880's decode, the best lead to insufficiency, and the WP_UNKNOWN_MOVES rejection record"}
- {"option": "Analysis's O4 unamended", "why": "It stages sufficiency to P5.13's weak draws and justifies the golden with a false 'only this catches it'. It understates cost as temporal-only and misses the surviving ADVERSARIAL record and the ground-truth contradiction."}

#### critiquesAdopted
- Evidence: the delayed draw's seed and configuration, the #880 and #449 decodes, and the WP_UNKNOWN_MOVES rejection survive in 58636e047's ADVERSARIAL_memory_edges_and_combiner.md (verified at line 1039 and about 1047-1140). Copy it as provenance too.
- Evidence and churn: probe sufficiency on this branch now with hand-traced circuits (#880's shape first), not only on P5.13's weak random draws
- Spec: §4.10's 'each instant starts from four-state values' contradicts the per-branch probe on which P5.D21 rests. It needs a user ruling on ground truth.
- Spec and evidence: the cost is not temporal-only. m_covering persists across instants and modes (ReferenceSimulator.cpp:1511, 1025, 1285), and the gate enumeration has no mode guard.
- Churn and evidence: the claim that only a precision golden catches the over-broad rule is false; testOneCauseTakingAClockFromActiveToUnknownHolds (TestReferenceSimulator.cpp:395-425) pins it (inferred, needs a mutant run)
- Spec: pin a precision golden only after the rule's final shape is ruled
- Evidence: the 80 ns case of the #449-shaped test hits the T+80 tie merge, which sets the mark directly (1543-1572). Separate it and mutate each delay case against the rule it actually pins.
- Churn and evidence: correct the false provenance in the test comment at TestReferenceSimulator.cpp:2009 and in ledger P5.25a, and do not call the new test '#449', since its delays and wiring are not recorded
- Spec: the candidate general rule (covering Unknowns read at their levels in later instants), to be put to the user if the probes confirm insufficiency

#### critiquesRejected
- Spec: 'loops mark plain-Unknown-fed Unknowns divergent, so code and spec differ'. §2.8 explicitly says loops set 'every new Unknown, since ternary iteration does not tell a race from an Unknown input', so ReferenceSimulator.cpp:2193-2197 follows the spec. It is a precision cost for the precision count, not a divergence.
- Churn's clear-released and spec's d-at-+50 counterexamples taken as proof the rule is insufficient. Each adds a second cause between the edges, outside the exact oracle's one-tick protocol and inside §2.3's deliberate 'Unknown both times, no rise'. They test the scope of the ground-truth ruling. Sufficiency is tested instead by #880's shape and the single-cause later-edge trace (D = Or50(q)).
- Evidence: 'no new row, P5.13's gate already tracks sufficiency'. §4.10 does gate P5.13 on 0 unsound outputs, but P5.25 is marked done, review (e) recommends the mark unconditionally, and hand-traced counterexamples exist now. Under the open-items rule, the design question gets its own row, which P5.13's gate references rather than duplicates.
- Analysis: '#880 was never traced' and 'seeds in neither tree'. Wrong, as above.

#### rulingsTouched
- P5.D21 (user's 'yes' of 2026-10-21): its basis moves from the gpu-canvas probe to on-branch tests plus the copied records, which the user should acknowledge. If the #880-shape or later-edge probe is unsound with the rule on, its wording ('a clock reaching a divergent Unknown') is insufficient and needs a new ruling.
- §4.10 and P5.13's oracle definition ('each instant starts from four-state values, as §2.8 says') against P5.D21's per-branch basis: a ground-truth ruling is needed. Recommended: per-world truth over one tick's consequences until quiescence. This narrows §2.8's 'from one instant to the next an Unknown is a value' to new ticks of causes.
- Review item (e), proposed 'as built: exactly what the rule needs': becomes conditional on the sufficiency probes. If they fail, the cross-instant general reading of covering Unknowns is the candidate, with cost measured first.
- P5.25 (marked done): 'needed' is re-closed on on-branch tests. 'Sufficient as built' becomes a new open row.
- P5.D20 (exact oracle before temporal mode): unchanged; it also becomes the confirming sufficiency and precision gate
- P5.7c (tie merge's pulse dropped unless the oracle needs it): depends on the on-branch P5.13 under the ruled ground truth, not on gpu-canvas figures

#### probesNeeded
- #880 shape as a reference test: a NOR latch at power-on U, released from both sides, read only through a delayed Or of itself at about 32 ns, clocking an SR flip-flop. Hand-trace the worlds first (each order takes the latch from U to a level). Reference Q a level where the trace gives {level, Unknown}: the rule as built is insufficient, so review (e) and P5.D21 go to the user. Reference Q Unknown: name the rule that covers it before citing sufficiency.
- Single-cause later edge: the in-tree racedLatch; D flip-flop with clock XNOR(Not16(q), Not100(q)) and D = Or(q, q) at 50 ns; release the latch and tick to +300. The trace predicts reference Q = 0 against exact {0, 1}. Q = 0 confirms insufficiency within the exact oracle's own protocol. Q = Unknown: find the covering path (for example a mark turn) and record it.
- Second-cause variants (D toggled at +50, or a T flip-flop's clear released between edges): run them to inform the ground-truth ruling's scope, not as sufficiency evidence
- Over-broad mutant: drop '(clock.divergent || clock.covering)' at ReferenceSimulator.cpp:1876-1877 and run testOneCauseTakingAClockFromActiveToUnknownHolds. If it fails, the existing test guards it. If it passes, the precision golden or a targeted test must be added.
- Needed-mutants: disable the pulse at 1876-1879, force covering off at 1808, and pass all-false covering at 1632. Run the minimal test and the #449-shaped test at 16 and 48 ns. Run the tie-merge mutant (1543-1572) on the 80 ns case. Each must fail where it is claimed to pin. A survivor gets its own row, which also closes P5.7e.
- Loop and memory covering paths: force covering off at 2197 and at about 1994 and run the whole TestReferenceSimulator. If one survives, add a case routing a divergent Unknown through a zero-delay loop or memory into a delayed clock.
- Functional-mode precision: in functional mode, a raced latch from an earlier tick, with clock = OR(x, q) and x falling, should hold (no world rises). If the reference stores Unknown, that is the lingering mark's precision loss outside temporal mode and goes into the cost statement.
- Later, in P5.13 with the ruled ground truth: both draws plus the pinned circuits, run with the rule on, removed, and over-broad. Expect 0 unsound outputs with the rule on and at least 1 with it removed. Any unsound output with the rule on is traced and goes to a ruling.

#### specChanges
- DEVELOPER_GUIDE.md 'Delays and Ties' (about lines 1092-1096): replace 'The exact oracle with delays shows the covering rule is needed' with the counterexample's shape. After the ruling on (e) and sufficiency, state the mark and its exact scope (and the general rule, if adopted).
- PLAN_05 §2.8: restate 'from one instant to the next an Unknown is a value' as applying where a new tick of causes begins (per the ground-truth ruling). Within one tick's consequences across delays, covering marks carry the worlds.
- PLAN_05 §2.10 third bullet: the hand argument written in. Basis: on-branch tests, with the gpu-canvas records as history. Scope as ruled.
- PLAN_05 §4.10: the oracle's definition rewritten per the ruling, so that it carries branches across the instants of one tick. The probe paragraph becomes dated history citing the copied files (tree f83308347; probe, logs and generator option lost; figures not comparable). The requirement gains sufficiency and the reported precision count, and the golden is pinned after the rule is final.
- PLAN_05 §6 P5.D21: basis rewritten; §7 P5.25: drop 'not built' and split into needed (settled on-branch) and sufficient (open, probes named); evidence table cites files
- LEDGER_05: P5.13 loses the gpu-canvas counts and gains pinned circuits, the oracle self-check and the sufficiency gate. P5.13a is closed by the copies. P5.25 gets the on-branch commits. P5.25a is updated to built (ebb2393f5), with its false 'probe's traced circuit' corrected. New rows: the covering rule's sufficiency; the ground-truth definition (user ruling); the functional-mode cost and precision of the lingering mark. Audit rows 183, 195 and 196 are updated.

#### codeChanges
- Copy b28bb61ad:.claude/ORACLE_delays_gpu_canvas.md and the delayed-oracle section of 58636e047:.claude/ADVERSARIAL_memory_edges_and_combiner.md verbatim under status headers
- Tests/Unit/Simulation/TestReferenceSimulator.cpp: correct the comment at about line 2009 (an analog, not the probe's traced circuit). Add a #449-shaped test, data-driven over 16 and 48 ns, plus a separately labelled 80 ns tie case. Add the #880-shaped and single-cause later-edge tests (their expected values per hand trace; if they expose insufficiency they land with the ruled fix, or as expected-fail rows until it lands).
- Loop- and memory-path covering cases if the mutants at 2197 and 1994 survive
- ReferenceSimulator.cpp: no change until the sufficiency and ground-truth rulings. If the rule changes, the reference changes first, then the spec text, per plan order.
- P5.13 (later): the oracle per the ruled ground truth; pinned circuits as fixed corpus members; the self-check; the per-seed precision count, pinned after the rule is final

#### testsAndMutants
- Minimal test and #449-shaped test at 16 and 48 ns: fail with the pulse at 1876-1879 disabled, with gate covering off at 1808, and with schedule covering dropped at 1632
- #449-shaped test at 80 ns: fails with the tie merge removed (1543-1572); the 1808 and 1632 mutants are not claimed there
- #880-shaped and single-cause later-edge tests: assert the hand-traced exact outcome (Unknown where the worlds disagree). They fail on the reference as built if the traces hold, which is the sufficiency evidence.
- testOneCauseTakingAClockFromActiveToUnknownHolds: must fail with the divergent/covering condition dropped at 1876-1877 (over-broad mutant)
- Loop and memory covering cases: fail with covering forced off at 2197 and at about 1994
- P5.13 self-check: fails with an oracle that merges to four-state values at each instant, since the #449-shaped finals then hold one Q
- P5.13 soundness: fails with the covering rule removed and with the tie merge removed. Precision count: moves with the over-broad mutant.

#### openRisks
- The sufficiency counterexamples are hand traces over code I read (ReferenceSimulator.cpp:1625-1630, 1839-1842, 1876-1879, 2193-2201), not runs. A mark-turn pulse or P5.D31's Unknown-to-level reading may cover them.
- If the ground truth is ruled per-world across a tick's instants, the most proper engine rule may be the general cross-instant level reading. Its unrestricted ancestor, WP_UNKNOWN_MOVES, fabricated moves in loops and ran about 5.7 times slower. The restricted form's cost and termination (pulses through memory feedback) are unmeasured.
- Enumerating covering slots independently loses correlation between paths from one source (for example Not16(q) and Not100(q)). That is sound but imprecise, and the precision count must absorb it.
- If the user instead rules four-state values at every instant, P5.D21 loses its basis entirely and the covering rule itself must be re-justified or removed

#### dependsOn
- P5.13
- P5.25
- P5.25a
- P5.7c
- P5.7e
- P5.D20
- P5.D21
- P5.D31
- review item (e)

### P5.42d  changed=True confidence=medium ruling=True

#### finalRecommendation
Adopt the analysis's D, corrected by the three critiques ("D-amended"). P5.42d becomes the engine-vs-export drift guard on every run and in CI, with an exact oracle. It is not a check-only generate mode.

1. Modes. Every run compares the text golden, compiles with iverilog, and runs the engine-vs-export differential. yosys and verilator run where the job asks for them. GENERATE_EXPECTED_SYSTEMVERILOG only changes "compare text" into "write text", and only after the same checks pass. There is no generate-mode CI job (P8.D6: "the differential on every run").

2. Oracle. DiffStep records 0, 1 or x, and the testbench compares x with !== 1'bx. The P5.42b warm-up (TestUtils.cpp:708-716) goes. The reset preamble's steps are checked too, not replayed unchecked. Each output gets a floor of checked readings, recorded and compared exactly. vvp's exit code is checked as well as the PASS line. The engine side settles to a checked fixed point: two identical captures in a row within a bound, otherwise it fails with "did not settle". Today it runs 20 blind updates. Stimuli are serialised (one data input per settle, the clock its own change), and the simultaneous-change vectors are kept, as the ruled P8.D2 states.

3. Explanations. A per-circuit explanations file is checked both ways in §4.11's shape. It uses cause classes, not ledger IDs (PLAN_rules §3, "no defect IDs"):
- engine-loop-timing: the stack, today P5.30b.
- export-power-on: the 1'b0 seeds of feedback regs via highLow, and of every Mux and Demux reg (SystemVerilogCodeGen.cpp:64-73, 726-731).
- export-x-merge: the mux `default: out = 1'b0` (SystemVerilogCodeGen.cpp:1117), DLatch `if (enable)`, and posedge 0->x.
- race.
Steps are listed only where probe P4 shows they are deterministic. An unlisted divergence fails. A listed one that no longer occurs fails. A malformed line or a circuit named twice fails.

4. Labels checked against the spec. Once P5.4d (nested wired ICs; this blocks the stack too, whose stack pointer nests level1_d_flip_flop) and P5.4e (IC parameters) are done inside plan 5, ReferenceSimulator becomes a third column on the same stimulus. The hand-written labels stay, so §4.11's rejection of derived labels is respected, but the reference checks each one:
- engine-loop-timing needs the reference to differ from the engine.
- export-* needs the reference and the engine to agree on Unknown while the export prints a level.
- race needs the reference's divergent mark (an accessor on m_divergent).
- A step where the engine and the export agree but the reference differs and is not divergent fails.
This closes the "two wrong answers agree" hole. That column is staged on P5.4d and P5.4e, a technical dependency inside plan 5, not on plan order.

5. The stack. Recommend (b), its 226 steps as engine-loop-timing entries that go stale when P5.30b6 lands. This changes P5.D30's literal interim ("recording the failing test"), so the user must choose between it and (a), a red test split into its own CTest entry. Do not present (b) as keeping P5.D30. "Goes stale when P5.30b6 lands" is a prediction (F1, R3). Some steps may need relabelling as race instead.

6. Tools and platforms.
- The text compare runs on every platform, so remove the Q_OS_LINUX QSKIP at TestSystemVerilogExport.cpp:540-541 and 915-916 for that step. Today macOS and Windows do not even compare the goldens.
- iverilog runs in every job that runs the suite: the Ubuntu matrix, i386, sanitizers, and macOS via Homebrew. Windows gets it if a packaged iverilog is available (probe), with /dev/null replaced by a temporary file. This widens P8.D6, so it needs a ruling.
- yosys and verilator run in one Linux job, which answers P8.16. All three go in the devcontainer.
- A CMake option requires the tools. When they are required, a missing tool fails. When not, the test is visibly not run and names the tool. It is never a silent qInfo skip.

7. Harness hygiene.
- Replace the 5 s waits with a generous hang guard that reports "timed out" and the tool's output. It is still a timeout, allowed for loop tests by CLAUDE.md, not a claim of no-wall-time compliance.
- Fail when the testbench file cannot be opened, and never write a golden afterwards (694, 858, then 873-880).
- Write debug files to a QTemporaryDir, not $HOME.

8. Recommended further ruling: bring forward P8.D1's seed and x-merge parts of the exporter, so that export-power-on and export-x-merge shrink at their cause. If the user does not rule this forward, the classed entries carry them until P8.4 and P8.5.

9. New rows:
- the Arduino twin: TestArduino.cpp:2565-2571 skips silently with a qInfo and claims the devcontainer has the tools, which it does not; 2889-2900 is flag-gated;
- R3's stale basis: the reference cannot flatten the stack's nested ICs until P5.4d;
- plan 8 §1.2's two false statements.

Cost: none in the app. CI pays the tool installs, 84 iverilog/vvp runs plus the engine-side stimulus on every run (and on the macOS runners), and yosys/verilator in one job. All of it is measured by probe P1 against the Test step's 10-minute cap (build.yml:157-158).

#### howItChanged
Against the corrected proposal (B): no check-only generate mode and no per-test QEXPECT_FAIL. The differential runs on every run, x is compared as x, the warm-up goes, and an explanations file is checked both ways.
Against the analysis's D, eight changes:
(1) The causes are classes, not ledger IDs.
(2) The export-side causes widen from K23 alone to the Mux/Demux seeds, the mux default and the latch/edge x cases.
(3) The reference becomes a third column that checks the labels, staged on P5.4d and P5.4e, with a ruling to move its divergent-mark accessor into plan 5.
(4) Serialised stimuli and a checked settle are added.
(5) The text compare runs on all platforms, and iverilog goes beyond Linux (needs a ruling).
(6) The vvp exit code is checked, and the preamble steps are checked too.
(7) The stack's treatment is presented as a narrowing of P5.D30 that needs a ruling, not as kept.
(8) Unseeding (P8.D1's parts) is offered as a cause-level fix that needs a ruling.
Also corrected: D's soundness claim, the stale prediction stated as fact, the Arduino precedent, and the misquoted §7 line.

#### rationale
Checked by me against the sources, marked verified (V) or inferred (I).

The gap is real (V). A normal run compares text only (TestSystemVerilogExport.cpp:881-893). The tools and the differential sit behind the flag (640-880), and no workflow installs the tools (ledger P5.42d). P5.40 already broke six classes without CI noticing (ledger P5.42b row 149). P8.D6, ruled by the user on 2026-10-19, already says "the differential on every run" (PLAN_08 §5, §2.8). So the corrected proposal's "check-only generate mode" adds a mode where the ruling removes the flag-gating. B is rejected.

B's per-test QEXPECT_FAIL is also not exact. TestUtils.cpp:560 calls QTest::qFail inside the capture loop without returning (V). Whether one QEXPECT_FAIL absorbs it is unknown (I, probe). And a per-test mark cannot tell 226 non-levels from 3.

On the critiques.

Churn critique.
(a) It is right that E and the "label check" are blocked by P5.4d and P5.4e (V: ledger rows 62-63). I extended this: the stack itself nests ICs too (V: create_level6_stack_memory_interface.py:121 instantiates level6_stack_pointer_8bit, whose generator at 95-96 instantiates level1_d_flip_flop). P5.4a also says "an embedded IC is not flattened" (V, row 59). So the spec critique's claim that "the reference can read the stack (R3)" is wrong today. R3's basis (PLAN_05 §3.6 line 819) is stale on this point and gets a row.
(b) It is right that the reference already computes divergence. ReferenceSimulator.h:33 and 264 hold m_divergent, it is private, and only an accessor is missing (V). So "cannot classify races before plans 6 and 8" was a plan-order statement, not a technical limit. The reference half of P8.D2's race mark can move, with a ruling.
(c) It is right that a hand label must be checked against the spec's computation. §4.11 (V, lines 1177-1186) rejected labels derived by heuristic. It did not reject checking a hand label against the reference.
(d) It is right that D silently left out P8.D2's serialised stimuli, which is part of the same ruling (V: PLAN_08 P8.D2 text). It is also right about the blind 20-update settle and the 10-minute Test step (V: build.yml:157-158).
(e) It is right that D's own build-dependence argument reaches macOS and Windows. The extra I found: the Linux QSKIP at 540-541 comes before the text compare (V), so even the tool-free golden comparison never runs off Linux. That part needs no ruling and no tools.

Spec critique.
(a) It is right that D narrowed P5.D30 while calling it "kept". The decision state at PLAN_05 line 649-651 (V) says "Keeping HEAD and recording the failing test remains the interim". So the stack's form is a user ruling. I recommend (b), the checked entries, for two reasons. TestSystemVerilogExport is one CTest test (CMakeLists.txt:1030, V), so a red stack masks any new failure in the other 91 classes, which is exactly the drift guard P5.42d asks for. And the entries are exact and go stale. I still present (a) as an option.
(b) It is right on cause classes over ledger IDs. §4.11 uses power-on and race classes (V). PLAN_rules §3 line 146 says "no history or defect IDs" for new tests (V).
(c) It is right that K23 is not the only export-side cause:
- Mux default 1'b0 (V: SystemVerilogCodeGen.cpp:1117).
- Mux and Demux regs seeded 1'b0 unconditionally (V: 726-731), which the evidence critique raised.
- DLatch and posedge-x cases. I did not re-read these lines; they rest on the critique and P8.D2's basis (I).
(d) It is right that "race steps appear only as explanations, never as passes" had no mechanism. The reference column with the divergent mark is that mechanism. Until it exists, D asserts agreement with the engine only, and that is how it should be described.
(e) Its proposal (4), to assign causes against the reference automatically, I take only as label checking, so that §4.11 is not overturned.

Evidence critique.
(a) It is right that P8.D1's branch measurement predicts probe P2's outcome B (V: PLAN_08 P8.D1 text).
(b) It is right on the Mux and Demux seeds (V) and on vvp's exit code being ignored (V: TestSystemVerilogExport.cpp:524-535, decided by substring).
(c) It is right that the Arduino code is a silent qInfo skip, not a fail-not-skip precedent. I did not re-read that file; it rests on the critique (I).
(d) Its unseeding idea is the most proper way to remove export-side divergences at their cause. It is plan 8's P8.4 under P8.D1, so I recommend it as a ruling, not as part of P5.42d's core.

Why D-amended beats a pure "list the divergences" design. Each step is either compared as 0, 1 or x, or listed by a class whose claim the reference checks once P5.4d and P5.4e land. No step is certified as a level the spec reads Unknown. The engine-only stage before then is stated as staging. Running cost is test and CI only, named and to be measured.

#### rulingQuestion
P5.42d offered two framed choices: a CI job that runs generate mode, or accept the gap. The recommendation is neither. It asks for these rulings:
(1) Bring P8.11 forward into plan 5, with the oracle part of P8.9: x compared as x, a per-output floor, explanations checked both ways, and serialised stimuli. P8.9's race counter in the core stays with plan 8. This touches PLAN_rules §1's order and P8.D9.
(2) Turn the stack's interim from "a red, failing test" (P5.D30's literal text) into "checked loop-timing entries that must go stale when P5.30b6 lands". The alternative (a) keeps the stack red, ideally as its own CTest entry so it does not mask the other 91 classes.
(3) Widen P8.D6 / plan 8 §2.8 from "the Linux jobs" to every job that runs the suite: the text compare everywhere, the iverilog differential wherever the tool can be installed.
(4) Move the reference half of P8.D2's race mark into plan 5. Only an accessor for ReferenceSimulator's existing m_divergent is needed.
(5) Optionally, bring forward P8.D1's power-on and x-merge part of P8.4: feedback, Mux and Demux regs left unseeded, and Mux/Demux/TruthTable as ?: trees. This removes the export-side divergences at their cause instead of listing them. P8.D1's reset source, which needs plan 6, stays.

#### rejectedOptions
- {"option": "A. Accept the gap", "why": "Engine changes in plans 5 to 7 can break the export's equivalence with CI green; P5.42b already showed it."}
- {"option": "B. Corrected proposal: CI job running generate mode check-only with QEXPECT_FAIL on the stack", "why": "It adds a flag-gated mode where P8.D6 rules the differential on every run. It keeps the warm-up that hides K23 and the other export seeds. QEXPECT_FAIL is per test, so it is inexact, and qFail in a loop (TestUtils.cpp:560) may not even be absorbed. It also leaves the vacuous testbench path, the 5 s bounds and the ignored vvp exit code."}
- {"option": "C. Developer run at each plan's checkpoint", "why": "Drift is seen only at landing, not per commit, and it is not CI."}
- {"option": "E. The reference as the only oracle now", "why": "Blocked inside plan 5 by P5.4d and P5.4e (the stack and every feedback register nest ICs). It also does not guard export-vs-engine drift, which is what P5.42d is about. Kept as the label-checking third column once it is unblocked."}
- {"option": "F. Separate labelled CTest class, flag unchanged", "why": "Packaging only. It inherits the mask and the inexact failure unless D's oracle comes with it, and excluding it by label is a silent skip. It can be D's packaging, using a visible not-run instead of -LE."}
- {"option": "Stack as a plain red test inside the single TestSystemVerilogExport CTest entry", "why": "It masks every new failure in the other 91 classes until P5.30b6. If the user keeps P5.D30 literally, split the stack into its own CTest entry."}

#### critiquesAdopted
- churn: E's real blocker is P5.4d/P5.4e (plan 5 rows), not the plan-8 race counter; I verified it extends to the stack (stack -> level6_stack_pointer_8bit -> level1_d_flip_flop)
- churn: the reference already has m_divergent (ReferenceSimulator.h:264), only an accessor is missing; the race mark's reference half can move to plan 5 with a ruling
- churn: hand labels checked against the reference (engine-loop-timing / export-* / race each with a checkable condition), which respects §4.11's rejection of derived labels
- churn: serialised stimuli, part of P8.D2, brought forward with the rest of its oracle
- churn: settle the engine side to a checked fixed point, not 20 blind updates (TestUtils.cpp settle)
- churn: name the 10-minute Test-step timeout in the cost (build.yml:157-158)
- churn+evidence: D's build-dependence argument reaches macOS/Windows; also the Linux QSKIP at 540-541/915-916 skips even the tool-free text compare
- spec: D narrows P5.D30's literal interim; the stack's form is a user ruling with (a) red test and (b) checked entries
- spec: cause classes (engine-loop-timing, export-power-on, export-x-merge, race), not ledger IDs, matching §4.11 and PLAN_rules §3
- spec: export-side causes beyond K23 (mux default 1'b0 at SystemVerilogCodeGen.cpp:1117, DLatch enable, posedge 0->x)
- spec: D's soundness sentence is too strong until the reference column exists; before then it asserts agreement with the engine only
- spec: the preamble steps are checked too, not only the warm-up removed
- spec: 'stale when P5.30b6 lands' is a prediction (F1, R3), marked inferred
- spec: a hang guard is still a timeout, not compliance with the no-wall-time rule
- evidence: P8.D1's measurement predicts probe P2's outcome B
- evidence: Mux/Demux regs seeded 1'b0 unconditionally (SystemVerilogCodeGen.cpp:726-731)
- evidence: vvp's exit code is ignored, PASS decided by substring (TestSystemVerilogExport.cpp:524-535)
- evidence: the Arduino code is a silent qInfo skip with a false devcontainer claim, not a precedent; it goes in the new Arduino row
- evidence: unseeding forward (P8.D1 seed/merge parts) as a ruling, to remove export divergences at their cause
- evidence: the misattributed §7 quote; §8's risk row is stale ('narrow fix chosen and gated by N7') and is corrected too

#### critiquesRejected
- spec: 'the reference can read the stack (R3)', rejected. P5.4a's row says an embedded IC is not flattened, P5.4d's qFatal blocks wired nested ICs, and the stack nests level6_stack_pointer_8bit, which nests level1_d_flip_flop (generators :121, :95-96). R3's basis is stale on this, and that gets a new row
- spec: deriving causes against the reference automatically, rejected as stated. It would make the reference's computation the label, which §4.11 rejected. Adopted as checking the hand labels against the reference instead
- spec: keeping the stack red as the recommended option, not adopted as the recommendation, because a red single-CTest class masks failures in the other 91 classes (CMakeLists.txt:1030). Still offered as option (a) for the user's ruling
- churn: none of its points is rejected outright. Its claim that the reference column can land 'as soon as P5.4d and P5.4e are done' is kept, but the column is described as staging, not as D's soundness

#### rulingsTouched
- PLAN_rules §1 plan order (user 2026-10-21) and P8.D9: P8.11 and the oracle part of P8.9 move into plan 5. Placement ruling needed (allowed by the user's 2026-10-30 placement rule)
- P8.D6 / PLAN_08 §2.8 (user 2026-10-19): content kept, timing moved to plan 5. Its 'Linux jobs' scope widened to every suite job, which needs a ruling
- P8.D2 (user 2026-10-20): x as x, both-ways explanations, a floor and serialised stimuli brought forward. The reference half of the race mark brought forward, which needs a ruling. The core's race counter stays with plans 6 and 8
- P5.D30 (user 2026-11-09): its interim 'recording the failing test' would become checked entries. This narrows a ruling, so the user chooses (a) or (b)
- P8.D1 / P8.4 (user 2026-10-16): optional forward move of the unseeding and ?: merge parts, which needs a ruling. The reset source stays with plan 6
- P8.16: answered. yosys and verilator run in one Linux job, confirmed by P8.17's measurement
- P5.42b (done row): its warm-up is removed, reopened as a sub-row
- P5.42d's own framing (a CI generate job, or accept the gap): neither is chosen, so the user decides
- §3.6 R3's basis ('the reference flattens the stack's ICs') is contradicted by P5.4a's limit and P5.4d. Not a user ruling, but its R3 verdict was given on that basis and needs re-checking
- P5.40 (power-on Unknown): not touched. The export-power-on entries are its consequence for the export

#### probesNeeded
- P1 baseline and cost: in a scratch worktree on relwithdebinfo with all tools, time GENERATE_EXPECTED_SYSTEMVERILOG=1 ./build/test_wiredpanda TestSystemVerilogExport -maxwarnings 0, then iverilog/vvp alone, yosys and verilator alone, and the engine-side stimulus alone. Compare against the 10-minute Test step. Outcome: 91 of 92 pass in well under the cap, so every-run is affordable; near the cap, split the job or raise the step timeout, and name the cost
- P2 warm-up mask: in scratch, record x, compare with !==, remove the warm-up, and run the six P5.42b classes. P8.D1's measurement predicts early-step divergences (engine x, export level). Count them per cause by also patching the mux default to x and unseeding the regs (P2b), so the classes are measured, not guessed
- P4 determinism: run the stack and the P2 classes twice and on i386 under the patched differential. Identical steps mean per-step entries; differing steps mean find the source (iverilog races, F1) and use per-circuit counts only for proven races
- P5 tool time: yosys synth and verilator lint on level9_cpu_16bit_risc and level9_multi_cycle_cpu_8bit under parallel ctest load, to size the hang guard
- P7 missing tool: run generate mode with iverilog off PATH. A FAIL confirms the correction to plan 8 §1.2; a skip means §1.2 was right and the code differs from my reading
- P8 stack labels (after P5.4d): run ReferenceSimulator on the stack under seed 0x5EEDC0DE and 48 steps, preamble included, and compare with the engine and iverilog at the 226 steps. If the reference gives levels that match iverilog, the engine-loop-timing labels are right and go stale at P5.30b6; if the reference reads Unknown (divergent), relabel those steps as race
- P9 unseeding (if ruling 5 is considered): emit the regs with no initializer and ?: trees in scratch, then run the patched differential on the six classes. If the export prints x exactly where the engine reads Unknown, the export-power-on and export-x-merge entries vanish
- P10 platform tools: check that brew icarus-verilog and an MSYS2 or choco iverilog install and run the testbenches on macOS and Windows runners; if Windows has no usable package, it is visibly not run there
- P11 two wrong answers (after the reference column exists): count steps where the engine and the export agree but the reference differs and is not divergent. Zero means the column is a guard only; nonzero is the gap an engine-only oracle leaves

#### specChanges
- DEVELOPER_GUIDE spec section (~896): no rule change. The differential is test harness, not semantics
- DEVELOPER_GUIDE SystemVerilog section (~1386-1394): every component export is compared with the engine on every run, x as x; known divergences are listed by cause class and checked both ways, and the reference checks each label; the regenerate flag only writes text
- CLAUDE.md Building and testing: name GENERATE_EXPECTED_SYSTEMVERILOG and GENERATE_EXPECTED_ARDUINO beside GENERATE_EXPECTED_SNAPSHOTS (an empty value still counts as set); name the tool-require option and which jobs install which tool
- Tests/README.md: the two modes, the explanations file's format, its cause classes, the both-ways rule and the reference label checks
- PLAN_05 §3.3 status, §7, and §8's risk row: the stack is carried as engine-loop-timing entries (or as a red CTest entry if the user rules (a)); remove the stale 'narrow fix chosen and gated by N7'; fix the misattributed 'recorded as failing, not hidden'
- PLAN_05 §3.5 K23: 'the warm-up hides it' becomes 'listed as export-power-on' (or 'fixed by the forward P8.D1 part', if ruled); add the Mux/Demux seeds and the mux default as export-side causes
- PLAN_05 §3.6 R3: correct its basis; the reference flattens the stack's top-level ICs only once P5.4d lets it build nested wired ICs
- PLAN_05 §9 Plan 8 bullet and PLAN_08 §2.7, §2.8, P8.9, P8.11: mark what is brought forward if ruled
- PLAN_08 §1.2: correct 'skip on a machine without the tools' (it fails on Linux; probe P7) and 'overwrites a golden only when every testbench passes' (a testbench that cannot be opened is skipped silently, and the golden is still written)

#### codeChanges
- Tests/Integration/TestSystemVerilogExport.cpp testSystemVerilogExportHelper (538-896) and testSystemVerilogExportFlat (910-1016): every run compares the text, compiles with iverilog and runs the differential; yosys and verilator run when the require option is set; the flag only switches compare to write, after the checks pass. The Q_OS_LINUX QSKIP (540-541, 915-916) is moved below the text compare, or removed where the tools exist
- Same file 693-694, 857-858: QVERIFY2 that the testbench file opens; never write the golden afterwards
- Same file 455-535: a generous hang guard with a 'timed out' message distinct from a tool failure; merged tool output in failure messages; check vvp's exitCode as well as the PASS line; parse 'PASS: N' against the per-output floor; a temporary file instead of /dev/null for portability
- Same file 606-613: a QTemporaryDir instead of $HOME/.wiredpanda_systemverilog_debug, kept only on failure
- Tests/Common/TestUtils.cpp: DiffStep expected values are 0, 1 or x; captureOutputs (553-566) records x instead of calling qFail; the warm-up (708-716) is removed; the preamble steps are recorded and checked; settle() runs to two identical captures within a bound, and failing that fails; randomStep serialises data changes, one per settle, with the simultaneous-change vectors kept as a separate set; the combinational captures and both testbench writers emit !== 1'bx for x
- New explanations file (e.g. Tests/Integration/SystemVerilog/differential_explanations.txt) and its reader: per circuit, cause classes engine-loop-timing, export-power-on, export-x-merge and race, with steps where deterministic; checked both ways; a malformed line or a duplicate circuit fails
- Tests/Common/ReferenceSimulator.h/.cpp (after P5.4d and P5.4e): a public read of each observed output's divergent mark for the instant, and the reference as the third column on the same stimulus, with each label's condition checked
- CMake: an option such as WIREDPANDA_REQUIRE_HDL_TOOLS with find_program REQUIRED, passed to the test as a definition; when it is off and a tool is missing, a QSKIP that names the tool
- .github/workflows/build.yml: install iverilog in every job that runs ctest (the Ubuntu matrix, debian-i386, macOS via brew, and Windows if a package exists); install yosys and verilator in one Ubuntu job; set the require option; revisit the Test step's 10-minute timeout after P1. sanitizers.yml gets the same for iverilog. coverage.yml and fresh-deps.yml are named explicitly
- .devcontainer: install iverilog, yosys and verilator
- Optional, if ruled (P8.D1 forward): App/CodeGen/SystemVerilogCodeGen.cpp leaves feedback, Mux and Demux regs unseeded (64-73, 726-731, 764-768) and emits Mux/Demux/TruthTable as ?: trees instead of case with default 1'b0 (~1104-1119); SV goldens regenerated and reviewed
- Ledger: new sub-rows for the warm-up removal (P5.42b1), the explanations file, the reference label column (blocked on P5.4d and P5.4e), harness hygiene, the platform scope, the Arduino twin (TestArduino.cpp:2565-2571 silent skip and false devcontainer claim; 2889-2900 flag-gated), R3's stale basis, and plan 8 §1.2's corrections

#### testsAndMutants
- The differential runs without the flag: emit And as '|' and overwrite the golden text by hand, so the text compare passes; a normal run must fail for every embedder and for the flat exports
- Regeneration refuses a wrong export: the same mutant with the flag set must fail and write no golden (git status clean)
- x as x: restore 'non-level recorded as 0'; the stack or the P2 classes must fail, either unexplained or stale
- The warm-up stays gone: reinsert TestUtils.cpp:713-716; export-power-on entries go stale and fail
- Both ways: delete an entry (unexplained, fails); add one for level2_half_adder (stale, fails); shift a step (fails both ways); a malformed line and a duplicate circuit each fail
- Label checks (once the reference column exists): relabel a stack step as export-power-on; the reference/engine condition must reject it; relabel a step as race where the reference has no divergent mark; it must fail
- Floor: kDiffSteps=0, or a testbench that checks nothing; 'PASS: 0' must fail
- vvp exit code: a testbench that prints PASS then calls $finish(1); it must fail
- Testbench file failure: make its path a directory; the test fails and writes no golden
- Hang guard: a sleeping tool stub must report 'timed out'; a stub that exits 1 with output must show the output
- Settle check: cap the settle at 1 update on a loop circuit; it must fail as 'did not settle'
- Serialised stimuli: revert to all inputs changing per settle; a test that counts changed inputs per serialised step fails
- Tools required: with the require option on and iverilog off PATH, configure or the test fails; with the option off, it is reported as not run, naming the tool
- Platform: text compare on macOS/Windows: corrupt one golden; macOS and Windows jobs must fail (today they skip)
- CI wiring: drop the iverilog install while keeping the require option on a scratch branch; the job fails; revert

#### openRisks
- The per-step explanations may be nondeterministic at loop races (F1) until stimuli are serialised and P4 is run
- The stack's entries may need relabelling instead of going stale after P5.30b6 (R3's step-9 precedent)
- The reference column waits on P5.4d and P5.4e. Until then the oracle is engine-relative, and that must be stated as such
- CI time on every run, and on macOS runners if widened, is unmeasured. The Test step's 10-minute cap may need changing
- If ruling 5 is not taken, export-power-on and export-x-merge entries live until plan 8, and plan 6's switch may add more (accepted by P8.D9)
- Windows may have no usable iverilog package; the differential there would be visibly not run

#### dependsOn
- P5.4d
- P5.4e
- P5.30b
- P5.30b6
- P5.42b
- P5.D30
- P5.26
- P8.D1
- P8.D2
- P8.D6
- P8.9
- P8.11
- P8.16
- P8.17
- K23
- R3

## The cross-item critic

### conflicts
- {"between": ["P5.4d+P5.4e (correction 1: bytes from IC::filesRead, 'built from'; test (ii) expects the reference to match the engine after a disk edit with no reload)", "P5.4f (step 2-3: disk if present, else filesRead; new spec sentence 'a live IC runs the definition the document holds now')"], "issue": "The two recommendations give different §2.14 and §2.13 rules for which bytes define an IC. In P5.4d's test (ii) they give opposite expected results: one says the reference reads the cached bytes, the other says it reads the edited file. Verified: the app watches every IC file and the files each one nests, and reloads instances when a file changes (App/Scene/ICRegistry.cpp:38-40, 70-76, 161-171, 204; ICRegistry.h:123-126). On open it reloads changed files and keeps a copy only for a file that is gone or unchanged (ICRegistry.cpp:211-233). So 'built from' and 'stored now' differ only in three cases: the window before the watcher fires, blob instances, and real reload failures in the app. P5.4d's oracle cannot see those failures. P5.4f's oracle races the watcher whenever a test does not pump events.", "resolution": "Rule the spec sentence once: 'stored now' as the semantics. The reference still flattens the bytes each instance was built from, so the oracle always compares the circuit the engine runs. Add a separate staleness check, which no recommendation proposes: after events are pumped, each instance's built-from bytes must equal the stored-now bytes (disk, the document's copy, or the registry blob). A mismatch is reported as an app reload defect. P5.4d test (ii) then expects two things: the reference matches the engine, and the staleness check fires until the watcher reloads. A user ruling is needed (it touches the §2.14 wording and the 2026-11-03 ruling)."}
- {"between": ["P5.4d+P5.4e amendment (a): 'Delays keyed by place (top element plus path)'", "(g) O5: a delay belongs to the definition element and is shared by every instance and nesting; per-place keying is rejected because it allows circuits no plan can build"], "issue": "These are opposite keys for the same stand-in. P5.4d's amendment re-creates O4, the option (g) rejects.", "resolution": "(g) wins on semantics, because plan 6 §2.3 compiles one template per definition and plan 7 §2.2 stores the parameter in the definition file. Strike P5.4d amendment (a). Inner delays are keyed by (definition identity, element id in the definition); top-level delays stay keyed by Element. Update P5.4d's testNestedDelaysByPlace to (g)'s testInstancesShareTheirDefinitionsDelays."}
- {"between": ["(g) (stand-in keyed by QString definition file path)", "P5.4d (definitions cached by absolute path plus bytes; keyOf hashes the filesRead bytes)", "P5.4f (DefinitionSource: kind, bytes, folder, identity, inBlobScope; blobs have no file path)"], "issue": "Three different identities for 'a definition'. (g)'s path key cannot name a blob definition, and diverges on relocation. P5.4d's (path, bytes) and P5.4f's source identity are not stated to be the same thing.", "resolution": "Define one DefinitionId (kind, plus file path or blob key, plus bytes hash). Use it for the per-netlist parse cache, definitionsOf/keyOf, the Delays stand-in, unreadable() reports and place addressing. (g)'s Delays.definitions becomes QHash<DefinitionId, QHash<int, qint64>>."}
- {"between": ["P5.4d (keyOf hashes filesRead bytes)", "P5.4f (definitionsOf includes blob bytes and every file a blob nests)", "(g) (keyOf folds each definition's effective inner delays; plus a new item for survival by element-id path at every scope)", "(f) (keyOf gives place only; type moves to one survives() predicate; §2.14 sentence 'definitions that IC was built from and its index path')"], "issue": "Five recommendations edit keyOf (verified as it stands: Tests/Common/ReferenceSimulator.cpp:165-177, type at :168 and :174) and the §2.14 survival bullet (PLAN_05 lines 318-326), each separately. The place basis is worded three ways: P5.4d leans to the id in the definition, (g) to the file id, and (f) says 'index path' as built. If (g)'s new id-path survival item is adopted, (f)'s sentence and (g)'s own fold both flip. (f) also has to be written together with (j).", "resolution": "One owner and one §2.14 rewrite, ruled as a package: the byte-source sentence (conflict 1), id-path survival yes or no, the survival predicate (place, type, output count), effective-delay folding, (j)'s edge-at-rebuild wording, and item 5's 'a snapshot carries a suspended instant'. Then one keyOf change. Use 'element-id path' everywhere instead of 'index path'."}
- {"between": ["(f) (reader-side count mismatch reported through recordError)", "P5.4f (unreadable() split from errorNets(), and errorNets counts two-driver nets only)", "P5.4d (counted errors for refused parameters, bad counts and malformed wires; stale-instance warnings kept apart from m_errorNets)"], "issue": "Verified: every reader limit and every conflict goes into one set through recordError (Tests/Common/ReferenceNetlist.cpp:353-355). Its callers are embedded IC :160, circular :164, definition :189, element :212, wire :245, input with more than one wire :279, receiver :332 and duplicate label :340. (f) adds a new reader limit to that set, while P5.4f removes reader limits from it.", "resolution": "Use three channels: errorNets() for driver conflicts only (:279, :332, :340); unreadable() for :160, :164, :189, :212, :245 plus (f)'s count check and P5.4d's refused parameters and bad wires; and a warnings list (W-numbers). Rewrite (f) and P5.4d to route their checks to unreadable()."}
- {"between": ["P5.43 (ICLoader declares IC pin defaults 'the same as the reference's openPinLevel (ReferenceNetlist.cpp:44-67)')", "P5.4d+P5.4e correction 3 (openPinLevel is deleted; the descriptor's pure sourceLevel is used at every level, with only the clock-pin Unknown as exception)"], "issue": "P5.43 anchors the app fix on a function P5.4d deletes. Verified: openPinLevel is at ReferenceNetlist.cpp:52.", "resolution": "The app's ICLoader and the reference both call the pure descriptor sourceLevel (P5.4d's C'), plus the §2.13 clock exception. P5.43's ICLoader change therefore depends on the C' ruling. Its fallback, if C' is declined, is the inner Element's isOn at load (the switch's saved level), with the clock pin forced to Unknown."}
- {"between": ["P5.43 (numbers the multi-driver warning W4; one presentation ruling for W1-W4)", "P5.4d+P5.4e (a new W-number for a stale nested instance)", "item 5 (a warning for H_eff's fallback; review item 6)", "§2.9's oscillation warning"], "issue": "Warning numbers are allocated in several places and the presentation ruling covers only W1-W4.", "resolution": "One warning registry: W1-W3 as they are (PLAN_05 P5.D28, P5.D34), W4 multi-driver, W5 stale instance, then the run-time oscillation and instant-limit warnings. One presentation ruling covers all of them."}
- {"between": ["P5.6d (3): an Unknown that stands for a level is completed (a standing Unknown is one level per round; one made by a change is one level until the slot's next change); fresh Unknowns are not completed", "T8+P5.7c P-5: a divergent mark carries its orders' values, Unknown included, so memory and loops branch over {old, due}", "P5.13a: ground truth is per-world over one tick, with four-state values only at a new tick; candidate cross-instant reading of covering Unknowns at their levels", "item 5: a new per-slot mark meaning 'moves at will until the instant ends'", "the shipped §2.8 ('from one instant to the next an Unknown is a value', Verilog no-edge, PLAN_05:240-243) and §2.3 ('Unknown both times ... does not rise', :162)"], "issue": "This is the largest conflict. Four recommendations each redefine how a reader takes an Unknown that may stand for levels, and they disagree on the same inputs:\n- P5.6d completes a standing Unknown (possibly from an earlier tick) to a level, but P5.13a keeps a pre-tick Unknown as a four-state value, as do §2.3 and §2.8.\n- In P5.7c's G1, N's old U (from a plain Unknown source u) is the value U in {U, due}, but under P5.6d the old U would be completed and the tie from an old Unknown disappears.\n- P5.7c judges G1 and P1 by §4.10's 'each instant starts from four-state values' (PLAN_05:1151), which P5.13a rewrites.\n- Item 5's moves-at-will mark is a fifth representation beside pulse, divergent and covering.", "resolution": "One ruling, made before any of P5.6d, P5.7c, P5.13a or item 5 is implemented. It classifies Unknowns: plain or standing at a tick's start, fresh power-on or rebuild, divergent within an instant, covering across a tick's instants, and pulsing or moving at will. For each class it says whether a reader completes it to levels, carries it as a value, or takes it as moving, and it fixes the ground truth that judges all of them. Each of the four recommendations is then re-derived against that ruling."}
- {"between": ["P5.6d (§4.6: joint (loop, step-cause) publication, outcomes only under M2)", "T8 (§4.6 extended: a branch that revisits a state takes its sink component's merge, replacing the 64-round skip)", "P5.13a (§4.10 rewritten to per-world across a tick)", "T8+P5.7c (judges G1, P1, MT and TR by §4.10 as written)", "item 5 (P11 judges H_eff's fallback against unbounded runs of the reference itself)"], "issue": "The oracle definitions are being changed piecemeal while being used as judges. Item 5's soundness check is self-referential: the reference with a cap is compared with the same reference without a cap, so a semantic error common to both passes.", "resolution": "Rule the oracle package once: §4.6 under M1 or M2 plus the cycle extension, and §4.10 under the ground-truth ruling. Judge item 5's H_eff fallback with T8's cycle-extended exact rounds rather than the uncapped reference. Re-derive every verdict made under the old §4.10 (P5.7c G1 and P1)."}
- {"between": ["P5.43 ('every view of a value (... an export) shows the value its net reads')", "P5.42d (export-power-on and export-x-merge kept as listed divergences until plan 8 unless optional ruling 5 unseeds the registers)"], "issue": "P5.43's spec sentence would be false for the SystemVerilog and Arduino exports: feedback, Mux and Demux registers are seeded 1'b0, and the mux default is 1'b0 (SystemVerilogCodeGen.cpp:64-73, 726-731, 1117, as cited by P5.42d; I did not re-read these lines).", "resolution": "Either narrow P5.43's sentence to the views of the live run, or make P5.42d's ruling 5 (unseeding plus ?: merges) a required part of the same change. The second is the more proper choice and needs the P8.D1 forward ruling."}
- {"between": ["item 5 (while an instant is suspended, observers see the state after the last instant that ended)", "P5.42d (the engine side settles when two captures in a row are identical)", "P5.43 (every view shows the value its net reads)"], "issue": "Under a suspension, two identical captures can occur mid-instant, so P5.42d's settle detector would declare a false fixed point. P5.43's view rule also needs the 'last instant that ended' qualifier.", "resolution": "Define settled as: no instant suspended and nothing due, with equal captures as a secondary check. Word P5.43's rule as 'the value its net reads after the last instant that ended'."}
- {"between": ["(g) (depends on (h) for the pending-publication wording; 'sources have no delay')", "review (h) and §2.11 (a clock's 'delay' is a phase, P5.D36, PLAN_05:272-277)"], "issue": "(h) is about a clock's phase delay, not propagation delay. Clocks publish nothing pending, so the dependency is mis-cited. 'A delay is part of its element' also collides with the clock's phase parameter, which inside an IC is a keyed parameter carried by P5.4e.", "resolution": "Say 'propagation delay' throughout (g)'s spec text, drop the (h) dependency, and list a clock's phase inside an IC under P5.4e."}
- {"between": ["P5.4d+P5.4e (dependsOn P5.4f)", "P5.4f (dependsOn P5.4d)"], "issue": "The two recommendations depend on each other, and each claims the other's resolver or records.", "resolution": "Treat them as one design built in one sequence: the byte-source ruling, then PandaFile widening (P5.4g ruling), then records with C', then the resolver, then keyed parameters, then the error taxonomy."}
- {"between": ["(g) (setMode loses its delays argument; constructor and rebuild store delays in every mode)", "item 5 (rebuilds and mode switches are deferred while an instant is suspended; rewrites review (b)'s analogy)", "review (b) (pending publications at a switch to functional mode land at once), still open"], "issue": "All three change the same functions (ReferenceSimulator.cpp:1007-1008, 1256-1270) with separate assumptions.", "resolution": "Co-design: a deferred rebuild or mode request carries the new delays and mode, and (b) is ruled in the same package as item 5."}
- {"between": ["P5.6d M2 (loop slots publish with a cause token (loop, event); touches the tie code, 1544-1566)", "T8+P5.7c (exact tie trigger: re-evaluate a self-fed node's zero-delay cone with its own publication withheld; value-set merge at 1564-1572)"], "issue": "Both rewrite the same tie code with different cause models. P5.7c's 'self-fed zero-delay cone' is a loop, which M2 treats as a unit. P5.6d also presumes P5.6b reading B, which is not yet ruled.", "resolution": "Implement after the P5.6b and Unknown-reading rulings, in one change to the tie code."}
- {"between": ["T8 (third trip alternative: the loop's due publications land as a divergent Unknown)", "item 5 (H_eff fallback: memory stores an Unknown that moves at will until the instant ends)"], "issue": "Both define what lands when an instant is ended by force, using different marks.", "resolution": "Decide both by the same extended oracle (T3) and the Unknown-class ruling in conflict 8."}
- {"between": ["P5.42d (race label = the reference's divergent mark, via an accessor on m_divergent)", "the Unknown-reading rulings (P5.7c, P5.13a, item 5)"], "issue": "Verified: m_divergent is cleared at each instant's end (ReferenceSimulator.cpp:1510-1511), while m_covering is cleared only at power-on and rebuild (:1025, :1285). P-5 would change the divergent representation. So 'race' has no stable definition yet.", "resolution": "Define the race label's condition (divergent within the instant, or covering) only after conflict 8 is ruled; the reference column comes after that."}
- {"between": ["P5.4d (C' descriptor refactor of plan 3)", "(f) (validate() rule in App/Element/ElementInfo.h)", "P5.43 (Port, ICLoader, Element and Simulation changes)", "P5.42d (CI and devcontainer; optional SystemVerilogCodeGen)", "P5.4f (app rows: explicit-reference format revision, reload fixes)"], "issue": "Each asks for its own placement ruling for app changes inside plan 5, whose scope is the spec and the reference.", "resolution": "Ask for one placement ruling covering all of them, under the user's 2026-10-30 placement rule."}

### gaps
- {"item": "conflict 8 (Unknown readings)", "gap": "No recommendation owns a single rule for how readers take each kind of Unknown, plus the ground truth that judges it. P5.6d, P5.7c, P5.13a and item 5 each assume their own."}
- {"item": "§2.14 rewrite", "gap": "No single owner for the survival bullet. (f), (j), (g) (delays and the id-path item), P5.4d/P5.4f (byte source, blob bytes) and item 5 (snapshots carry a suspension) all edit it separately."}
- {"item": "P5.4d / P5.4f staleness check", "gap": "Neither proposes checking that the bytes an instance was built from equal the bytes stored now after events are pumped. That check is what reconciles 'built from' with 'stored now' (conflict 1)."}
- {"item": "P5.4d claim 'loadFromBlob records none into filesRead'", "gap": "Partly wrong, verified. IC::loadFromBlob records the files the blob nests (App/Element/IC.cpp:351) and keeps the blob's own bytes in m_loadedBlobSnapshot (IC.cpp:352, IC.h:200), which is private with no accessor. The blob's built-from bytes need a public accessor (an app change). P5.4f instead reads the registry's current blob, which is 'stored now'."}
- {"item": "P5.4f nested.panda format 5.1", "gap": "The synthesis says it did not re-decode the file; nobody in the ten verified it. PandaFile's current-only gate is verified (Tests/Common/PandaFile.cpp:459). The decode of nested.panda and the seven BackwardCompatibility files must be re-run before the P5.4g scope ruling is asked for."}
- {"item": "Malformed counts in files the app opens", "gap": "(f) and P5.4d count such records in the reference, and P5.4f asserts unreadable() is empty for every circuit the app opens. The app silently clamps out-of-range counts (Element.cpp:900-909, cited). No spec rule or app row says what the app does with such a file: warn, refuse, or accept."}
- {"item": "Rx with no Tx", "gap": "Already an open point in the plan (PLAN_05:942, verified; the §2.2 text at :148-149 says it reads its input's default; ReferenceNetlist.cpp:343-344 returns Unknown, verified). P5.4d proposes a new row and P5.43 does not mention it. One row, resolved with C' (the Rx record's descriptor default)."}
- {"item": "item 5 P11", "gap": "It judges soundness against the uncapped reference itself. It needs an independent truth: T8's cycle-extended exact rounds."}
- {"item": "(g) and P5.4d inner place", "gap": "(g) relies on ReferenceNetlist.cpp:215 and Scene.cpp file ids. Under P5.4d's records no Element scene exists for definitions, so the id comes from the record. The two must cite the same basis."}
- {"item": "P5.43 and P5.4d both changing ICLoader boundary ports", "gap": "Stale-instance handling (P5.4d: the app keeps the first min(saved, new) keys, IC.cpp:269-280) and P5.43's declared defaults (ICLoader.cpp:606-609, 676-678) both edit the boundary path. There is no stated order, and no test of nested defaults combined with a stale instance."}
- {"item": "P5.42d stack dependency", "gap": "Verified that the stack nests file-backed ICs through instantiate_ic (create_level6_stack_memory_interface.py:121; create_level6_stack_pointer_8bit.py:95-96). So it depends on P5.4d, not P5.4f. Its citation of P5.4a's embedded-IC limit is irrelevant."}
- {"item": "Unverified claims carried in the syntheses", "gap": "Not verified by anyone, and each needs its stated probe:\n- (f): an MCP or shortcut morph between memory types with different port counts;\n- P5.13a: ebb2393f5 contains the covering mark;\n- P5.42d: tool timings and Windows iverilog availability;\n- P5.4d P6: filesRead complete for definition-instantiated nested ICs (IC.cpp:128, 326, 351 record reads, verified; the fileUnchanged branch at :250-263 is not traced);\n- every hand trace: P5.6d P1-P3, P5.7c G1/P1/MT, P5.13a #880 and the later edge, item 5 P4b/P10/P14/P15."}
- {"item": "P5.43 ICLoader nested defaults", "gap": "loadBoundaryPorts repeats at each nesting level. The declared default must hold through nesting, and the only test proposed is at depth 1."}
- {"item": "Delays inside embedded ICs", "gap": "(g) defers embedded identity to P5.4f, but P5.4f does not mention delays. Under the DefinitionId of conflict 3, the blob key plus bytes must be addressable by the stand-in."}

### remainingAvoidance
- (g) rejects O6 (P7.1's propagationDelay parameter brought forward) partly because it overturns P6.D5 and P7.D3/D4. It keeps a reference stand-in and adds a test-only override seam to plan 6's core that no user path reaches. Bringing the parameter forward would make delays real file data, including in block files, which (g) rejects only for lack of a parameter map. With churn excluded, that is arguably more proper. It should be put to the user as an explicit ruling, not rejected.
- P5.42d presents P8.D1 unseeding as optional. Given P5.43's rule that every view shows its net's value (conflict 10), it is the proper fix. Listing export-power-on and export-x-merge divergences until plan 8 is the staged option.
- P5.4f makes the reference follow the app's as-built rule that a file copy is never used beneath a blob, pending a ruling. That uses master's behaviour as the standard. The proper default is the spec rule 'a copy stands for its file at every depth', with the app defect row, unless the user rules otherwise.
- P5.4d's fallback, a transient Element if C' is declined, is flagged correctly. Keep it a fallback only.
- P5.13a lands its sufficiency tests as expected-fail rows until the fix lands. That is acceptable only if each row names its ruling and fails if it unexpectedly passes.
- P5.42d makes Windows iverilog conditional on 'a packaged iverilog'. Building or vendoring iverilog for Windows CI was not considered.

### userRulingsNeeded
- Package A: P5.6b reading; the loop model M2 or M1 (P5.6d); the unified reading of each Unknown class across P5.6d(3), P5.7c P-5, P5.13a and item 5's fallback mark, including whether a standing pre-tick Unknown is completed or kept as a value (this narrows or keeps §2.3 and §2.8, P5.D22, P5.D4); the §4.10 ground truth (per-world within a tick); the §4.6 changes (joint loop publication; sink-component merge for cycling branches); P5.6c's mark-turn pulse reopened.
- Package B: 'built from' or 'stored now' for an IC's definition, with the proposed staleness check; inner-node survival by element-id path at every scope (narrows P5.8 and plan 6 §2.7); the §2.14 survival sentence together with (j); an inner propagation delay as part of the definition; P5.D19 conformance (deleting keepsState); one DefinitionId.
- Reader scope: overturn the 2026-11-03 'current format only' scope (P5.4g) for every definition; confirm that IC::filesRead bytes, and a new blob-bytes accessor, fall within the second-reader ruling.
- Package C, placement in plan 5: the C' pure-descriptor refactor (plan 3 product); the validate() memory rule; the Port and ICLoader changes and deletion of Element::isValid; removal of the red 'required but unconnected' UX; P8.11 and the P8.9 oracle brought forward; the race-mark reference half; P8.D1 unseeding (required if P5.43's view rule includes exports); P8.D6 widened to every platform; P5.D30's interim for the stack (checked entries, or a red, separate CTest entry); the app rows for an explicit-reference format revision.
- Package D: P5.D9's budget becomes a deadline-triggered suspension with H_eff (narrows 'trips only when rounds repeat a state'); §2.12's deadline checked between rounds; review (b) together with deferred mode switches; review items 6 and 7; a warning registry W1-W5 plus the run-time warnings, with one in-app presentation for all.
- (g): keep the stand-in and plan 6 test seam until P7.1, or bring P7.1's propagationDelay parameter forward (O6), overturning P6.D5 and P7.D3/D4. Also amend plan 6 §2.2's 'instead of from its caller'.
- P5.4d: §2.13 behaviour and warning for a stale nested instance (after probe P2).
- P5.13a: acknowledge that P5.D21's basis moves from the gpu-canvas probe to on-branch tests; re-rule P5.D21's wording if the #880-shape or later-edge probe shows the covering rule as built is insufficient.
- T8: adopt the extended exact rounds (sink-component merge) as the judge of the trip rule.

### probesToRunFirst
- P5.4d P1: a wired nested level1_d_flip_flop inside a Circuit in TestReferenceSimulator. A qFatal in CircuitBuilder::connect confirms the mechanism, which blocks P5.42d's stack column and every nested test.
- Staleness window (conflict 1): load an IC, edit its file on disk, then (a) read filesRead and the engine's outputs before pumping events, and (b) read them again after QCoreApplication::processEvents until the watcher fires. If (b) reloads, 'built from' and 'stored now' differ only transiently, which supports the staleness-check reconciliation. If (b) does not reload, that is an app defect under 'stored now'.
- P5.4d P6: filesRead completeness for nested ICs on the fileUnchanged branch (IC.cpp:250-263) and on cache hits.
- P5.4f decode: re-decode Examples/nested.panda and the seven BackwardCompatibility nested.panda files, recording the format revision and record keys, before the P5.4g scope ruling is asked for.
- P5.43 P1: the open IC clock pin's default, status and outputs on HEAD, compared with ReferenceSimulator (expected: master Error, reference Unknown).
- (f) probe 1: a qFatal on 'survives && input counts differ' across the whole suite (expected: never hit).
- Package-A probes, each a hand trace not yet run: P5.6d P1 (Xor outside versus inside the loop, against a port of gpu-canvas's exactRounds); P5.7c G1 (HEAD against :1569 off); P5.13a's #880 shape and the single-cause later edge; item 5 P4b (a landed mark cleared at the cut). Each outcome changes what package A must decide.
- P5.42d P1 (CI time) and P2 (what the warm-up masks): these set whether every-run differential testing fits the 10-minute Test step.

### orderOfWork
- 0a. User ruling package A, the standard everything is judged by. It covers: P5.6b (loop event reading A or B); P5.6d's model (M2 or M1); the unified Unknown-class reading (conflict 8), including whether a pre-tick standing Unknown is completed (P5.6d) or kept as a value (§2.3, §2.8, P5.13a); the ground truth (§4.10 per-world within a tick, from P5.13a); and the §4.6 oracle changes (joint loop publication, T8's cycle extension). Nothing in P5.6d, P5.7c, P5.13a, T8 or item 5 is implemented or judged before this package.
- 0b. User ruling package B, §2.14 and definitions. It covers: 'built from' or 'stored now', with the staleness check (conflict 1); survival by element-id path at every scope ((g)'s new item); the survival predicate (place, type, output count) with (j)'s edge wording ((f)); delays as part of the definition; one DefinitionId; and the 2026-11-03 scope widening (P5.4g, P5.4f) plus confirmation that filesRead bytes fall within the second-reader ruling.
- 0c. User ruling package C, scope and placement. It covers: app changes in plan 5 (C' descriptor refactor, validate(), the Port split and ICLoader, CI, the blob-bytes accessor); P8 forward moves (P8.11, the P8.9 oracle part, the race-mark reference half, P8.D1 unseeding, which conflict 10 makes non-optional); P5.D30's interim form for the stack; and P8.D6 widened to every platform.
- 0d. User ruling package D, run-time limits. It covers: P5.D9 and §2.12 (deadline suspension, H_eff), review items 6 and 7 and (b), the warnings registry W1-W5 plus the run-time warnings, and one presentation for all of them.
- 1. Cheap probes that inform the rulings, run in parallel in scratch trees (list in probesToRunFirst).
- 2. (f) part that needs no ruling: delete the unreachable keepsState branch after (f) probe 1 confirms it is never hit, and add the validate() rule if placement is ruled. The keyOf and survives() change waits for 0b.
- 3. P5.42d harness hygiene that is independent of semantics, and can start right after 0c: x compared as x, warm-up removed, vvp exit code checked, testbench-open failure, QTemporaryDir, text compare on every platform, the CI tool installs, P1 timing. Explanations stay engine-relative until step 9.
- 4. Reader and records (after 0b, 0c): PandaFile format widening, then P5.4d records with C', then P5.4f resolver and blob sources, then P5.4e keyed parameters, then the three-channel error taxonomy (conflict 5), then the stale-instance warning W5, then the staleness check.
- 5. Single §2.14 and keyOf change: place by element-id path, the survives() predicate, the DefinitionId bytes hash, and the folding of (g)'s effective inner delays. Then (g)'s Delays stand-in keyed by (DefinitionId, element id), with setMode's argument removed.
- 6. P5.43 app changes (after 4 for C'): the Port conflict and missing-wire split, ICLoader declared defaults through the descriptor's sourceLevel, deletion of Element::isValid, a plan 6 row for input-slot publishing, W4.
- 7. Oracle ports (after 0a): P5.9 §4.6 exact rounds with the cycle extension and the M2 or M1 publication rule, and P5.13 §4.10 under the ruled ground truth.
- 8. Semantic core in one coordinated change set (after 0a and 7): P5.6d (Path, loop causes, completions or their replacement), P5.7c P-5 with the exact tie trigger and the §2.10 inertial text, P5.13a's covering sufficiency fix if the probes confirm it, then T8's trip rule decided by T3.
- 9. Item 5's suspension and H_eff (after 0d, 7, 8), judged by the extended exact rounds. Then P5.42d's reference column, with race labels defined against the ruled marks (after 4 and 8).
- 10. P5.30b6, plan 6: engine conformance, including the test-only delay seam, or P7.1 brought forward if ruled.
