PROGRAM = player
COMPILE_TARGET = x86_64-unknown-linux-musl

.PHONY: $(PROGRAM).zip

$(PROGRAM).zip:
	cargo build --target=$(COMPILE_TARGET) --release --features disable-debug-draw
	rm -f $(PROGRAM).zip
	set -e; \
	stage=$$(mktemp -d); \
	trap 'rm -rf "$$stage"' EXIT; \
	cp target/$(COMPILE_TARGET)/release/$(PROGRAM) "$$stage/$(PROGRAM).bin"; \
	cp -r Cargo.toml src "$$stage/"; \
	if [ -f Cargo.lock ]; then cp Cargo.lock "$$stage/"; fi; \
	printf '%s:\n\tmv %s.bin %s\n' '$(PROGRAM)' '$(PROGRAM)' '$(PROGRAM)' > "$$stage/Makefile"; \
	(cd "$$stage" && zip -r "$(CURDIR)/$(PROGRAM).zip" *)
