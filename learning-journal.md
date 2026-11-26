# ft_malcolm learning journal

## Session 1, 25 November 2026

Reviewed the arp-host-b checkout against [[en.subject.pdf]], especially printed pages 5 to 8 and 10. Ran `make` with the existing Makefile. The build stopped during compilation. Runtime behaviour has therefore only been reviewed from source.

| Subject requirement | Evidence in this checkout |
| --- | --- |
| C, Makefile, executable named ft_malcolm | C sources and the usual Makefile rules are present. The output name is correct. Compilation stops at the unused static function on line 12 of src/main.c. |
| Four arguments in the specified order, IPv4 only | The expected order appears in commented code. The active main accepts no arguments. IPv4 and MAC parsing helpers exist in src/parser.c. |
| Handle invalid input carefully | The MAC helper checks length, separators and hex digits. The IPv4 helper prints errno for invalid text even though that result does not supply an errno diagnosis. It also assumes valid output pointers. Neither helper is reached from main. |
| Mandatory programme behaviour | The active path listens on a hardcoded interface and prints bytes. The matching function is a stub. The single reply and normal completion are absent. Ctrl+C behaviour was not tested. |
| Environment and restrictions | No project global variable found. The mandatory function list omits bind and exit, both used in src/main.c. The Makefile also links readline without an evident use. The required VM and Linux kernel version above 3.14 were not verified. |

### First exercise

Compare the definition of `parser` at line 12 with the active `main` at line 79. A function definition gives the compiler a body to compile. A function call makes that body reachable from the caller. Here `static` limits the function to this source file, so the compiler can see whether anything calls it. The Makefile treats warnings as errors.

**Open question.** Which function does main call, and what does that tell you about the warning on parser?

**Resume here.** Record the learner’s answer before moving on to how main receives the four arguments. No source edits made during this session.

### Learner checkpoint 1

The learner confirmed that the active main is a debugging entry point and parser is a placeholder. The current path attempts interface lookup even with no arguments. The intended entry point checks the count first. Four user arguments plus the programme name give ac equal to 5. On a count mismatch, the learner chose a usage diagnostic on stderr and exit status 1. Page 7 specifies the count and order. The stream and exact failure status are implementation choices.

Next exercise: distinguish a correct argument count from valid argument contents using a malformed IPv4 address. Predict the first observable result before editing code.

### Learner checkpoint 2

The learner correctly predicted an invalid IP diagnostic for 192.168.1.999. Each IPv4 octet ranges from 0 to 255. Echoing the offending argument makes the error actionable, as in the example on page 8.

Next exercise: read parse_ip and identify what its current diagnostic actually prints for invalid source IP text.

### Why show the rejected value?

The learner correctly distinguished reporting a failure from stopping processing. Showing the original input is a usability choice illustrated on page 8. It lets someone who supplied two IP addresses spot the typo. For invalid text, inet_pton returns 0 and errno has no diagnostic meaning. parse_ip can return failure to main, which can end the programme with a nonzero status. One diagnostic is enough.

### Step 3 review

Both invalid IPv4 diagnostics now identify the field and echo the input. Each successful conversion runs twice because the second condition calls inet_pton again. Next exercise: keep the first return value and test it in both conditions.

### Why a local result helps

For valid input the first conversion returns 1, so the comparison with 0 is false. C evaluates the else if condition next, which calls the function again and writes the same output. A local int preserves the result for both checks. Power of Ten rule 7 supports checking return values, while avoiding the repeated conversion is a separate clarity improvement.

### Step 4 review

Both addresses are converted once and both statuses are checked. The parser passes the compiler syntax and warning check. The target conversion currently precedes the source error checks, so a valid target can be written even if the source is invalid. The next exercise is to finish checking the source before starting the target conversion. The two output pointers still lack null checks.

### Step 5 review

The revised parser checks the source before converting the target and reuses one status variable. On Linux the fixed AF_INET argument is supported, so a separate unsupported family diagnostic adds no value here. Success is exactly 1. The learner identified duplication across source and target. Next exercise: design the signature of a single address parser, using parse_mac as a reference and leaving source or target diagnostics to the caller.

### Design clarification

The learner asked how the failure condition works and how a senior reviewer would simplify the design. A return of 1 makes the failure condition false and permits progress. Every other result takes the failure path. The recommended split is one IPv4 conversion per parser call, with the caller owning argument roles and diagnostics. This also permits testing the parser with a single input and output.

### Step 6 review

The single address signature matches the header and the caller checks all four results. The build reports unused parser and uninitialised output pointers. A pointer declaration provides no destination object. Source and target also need separate storage if both values must survive parsing. The next exercise is to describe storage for one IPv4 result and how to pass its address. Further review found differing success conventions, duplicate IP diagnostics and a missing null output check in parse_ip.

### Step 6 remains open

The previous completion label was incorrect. The caller must supply a real destination object. In a declaration the star indicates a pointer type. At the call site ip passes an address, while dereferencing ip would access the destination. A pointer passed into parse_ip can already designate caller owned storage, so the helper needs no extra local IPv4 object.

### Step 6, current checkout

The latest parser uses distinct IPv4 objects and main calls parser. The build succeeds. Each MAC destination currently occupies one byte although parse_mac writes six, causing an out of bounds write on valid input. The next exercise is for the learner to propose the storage change. A later review item is the inverted parser result check in main. Reread the source on every iteration and present one unsolved problem at a time.

### MAC storage verified

Both MAC destinations now have six elements and are passed directly to parse_mac. The bounded loop writes indices 0 through 5. The build succeeds. Step 6 remains open. Next exercise: trace how main interprets parser returning 0 and how the failure case behaves.
