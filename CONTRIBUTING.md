# Contributing to ECU Simulator

Thank you for your interest in contributing! This document provides guidelines for contributing to the ECU Simulator project.

## Table of Contents
- [Code of Conduct](#code-of-conduct)
- [How to Contribute](#how-to-contribute)
- [Development Setup](#development-setup)
- [Coding Standards](#coding-standards)
- [Testing Requirements](#testing-requirements)
- [Pull Request Process](#pull-request-process)

---

## Code of Conduct

### Our Standards

- **Be Respectful**: Treat all contributors with respect
- **Be Collaborative**: Work together toward the best solution
- **Be Patient**: Help others learn and grow
- **Be Constructive**: Provide helpful feedback

### Not Acceptable

- Harassment, discrimination, or offensive language
- Personal attacks or trolling
- Publishing others' private information
- Other unethical or unprofessional conduct

---

## How to Contribute

### Reporting Bugs

**Before submitting**, check if the bug has already been reported in Issues.

**When reporting**, include:
- STM32 board model and revision
- Firmware version
- Steps to reproduce
- Expected vs. actual behavior
- Photos or scope traces if relevant
- Error messages or console output

**Example**:
```markdown
## Bug Report: CAN Response Timeout

**Board**: STM32F103C8T6 Blue Pill
**Firmware**: v1.0.0
**CAN Tool**: ELM327 USB adapter @ 500 kbps

**Steps**:
1. Connect CAN bus with 120Ω termination
2. Send request: `7DF#0201050000000000`
3. Wait for response

**Expected**: Response `7E8#03410500000000` within 50ms
**Actual**: Timeout after 5 seconds, no response

**Scope trace**: [attached image showing CANH/CANL signals]
```

### Suggesting Features

Use GitHub Discussions or Issues with `[Feature Request]` tag.

Include:
- Problem the feature solves
- Proposed solution
- Alternative approaches considered
- Impact on existing functionality

---

## Development Setup

### Prerequisites

1. **STM32CubeIDE** 1.13.0+
2. **Git** for version control
3. **Hardware**: STM32F103 board + peripherals
4. **CAN analyzer** for testing (optional but recommended)

### Fork and Clone

```bash
# Fork the repository on GitHub
# Then clone your fork:
git clone https://github.com/YOUR_USERNAME/ECU-Simulator.git
cd ECU-Simulator

# Add upstream remote
git remote add upstream https://github.com/ORIGINAL_OWNER/ECU-Simulator.git
```

### Import to IDE

1. Open STM32CubeIDE
2. **File → Open Projects from File System**
3. Select cloned directory
4. **Finish**

### Build and Test

```bash
# Build firmware
make clean && make all

# Flash to board
# (Use CubeIDE Debug or openocd command)

# Run tests (see docs/Testing_Guide.md)
```

---

## Coding Standards

### C Code Style

**Follow existing project style**:

```c
/* Function header comment */
/**
 * @brief  Brief description
 * @param  param1: Description
 * @retval Return value description
 */
void MyFunction(uint8_t param1) {
    // Single line comment
    uint32_t localVar = 0;  // Comment aligned
    
    /* Multi-line comment
     * for complex logic
     */
    if (condition) {
        // Code indented with 4 spaces (or tab)
    }
}
```

**Naming Conventions**:
- Functions: `PascalCase` for HAL, `snake_case` for application
- Variables: `camelCase` or `snake_case`
- Constants: `UPPER_SNAKE_CASE`
- Typedefs: `Type_t` suffix

**Example**:
```c
#define MAX_SENSORS     6
typedef struct {
    uint16_t value;
} SensorData_t;

void ecu_scale_analog_value(void);
uint16_t ecuValue;
```

### File Organization

- **Headers**: `Core/Inc/module.h`
- **Sources**: `Core/Src/module.c`
- **Docs**: `docs/Document_Name.md`

**Header Guards**:
```c
#ifndef INC_MODULE_H_
#define INC_MODULE_H_
// ... content ...
#endif /* INC_MODULE_H_ */
```

### Documentation

**Inline Comments**:
- Explain *why*, not *what* (code should be self-explanatory)
- Comment complex algorithms or non-obvious logic
- Use TODO/FIXME/NOTE tags for actionable items

```c
// TODO: Implement EEPROM calibration storage
// FIXME: Encoder debounce too aggressive
// NOTE: Delay required for LCD I2C timing
```

**Markdown Docs**:
- Use clear headings and structure
- Include code examples where helpful
- Add tables for reference data
- Link to related documents

---

## Testing Requirements

### Before Submitting PR

**All PRs must pass**:

1. **Build Test**: Clean build with no errors/warnings
2. **Hardware Test**: Functions on real hardware
3. **Regression Test**: Doesn't break existing features

### Test Coverage

**For new features**, provide:
- Test procedure in `docs/Testing_Guide.md`
- Example CAN frames or test data
- Expected results

**Example**:
```markdown
### Test: New PID 0x0F (Intake Air Temp)

**Procedure**:
1. Send CAN request: `7DF#02010F0000000000`
2. Verify response: `7E8#03410F00000000`
3. Adjust pot #7 → Value changes

**Pass Criteria**: Response within 50ms, value range 0-255
```

### Manual Testing

Follow **docs/Testing_Guide.md** procedures for:
- Power supply verification
- ADC input validation
- CAN communication tests
- LCD menu functionality
- OBD-II protocol compliance

---

## Pull Request Process

### 1. Create Feature Branch

```bash
git checkout -b feature/new-pid-support
# or
git checkout -b fix/can-timeout-bug
```

**Branch naming**:
- `feature/description` - New functionality
- `fix/description` - Bug fixes
- `docs/description` - Documentation only
- `refactor/description` - Code restructuring

### 2. Make Changes

- Write clean, documented code
- Follow project style guide
- Test on hardware
- Update documentation

### 3. Commit Changes

**Good commit messages**:
```bash
git commit -m "Add support for PID 0x0F (Intake Air Temp)

- Added ADC channel 7 for temperature sensor
- Implemented OBD-II response in ecu_send_respond()
- Updated menu to display new sensor
- Added test procedure in Testing_Guide.md

Tested on STM32F103C8T6, verified with ELM327 scan tool"
```

**Bad commit messages**:
```bash
git commit -m "fixed stuff"
git commit -m "updates"
```

### 4. Update CHANGELOG

Add entry under `[Unreleased]` section:

```markdown
## [Unreleased]

### Added
- Support for PID 0x0F (Intake Air Temperature)
- ADC channel 7 for additional sensor input

### Fixed
- CAN timeout issue with back-to-back requests
```

### 5. Push and Create PR

```bash
git push origin feature/new-pid-support
```

On GitHub:
1. Click "New Pull Request"
2. **Title**: Clear, descriptive (e.g., "Add support for PID 0x0F")
3. **Description**: 
   - What: Changes made
   - Why: Problem solved
   - How: Approach taken
   - Testing: What was tested

**PR Template**:
```markdown
## Summary
Adds support for PID 0x0F (Intake Air Temperature) per OBD-II spec.

## Changes
- Added ADC channel 7 configuration in adc.c
- Implemented PID 0x0F response case in obd.c
- Extended menu system to show air temp
- Updated ecu_config.h with air temp range

## Testing
- ✅ Built successfully (0 errors, 0 warnings)
- ✅ Tested on hardware (STM32F103C8T6 Blue Pill)
- ✅ CAN response verified with ELM327
- ✅ Value changes correctly with pot adjustment

## Screenshots
[LCD showing air temp reading]

## Checklist
- [x] Code follows project style guide
- [x] Documentation updated
- [x] CHANGELOG.md updated
- [x] Tested on real hardware
- [x] No regressions in existing features
```

### 6. Review Process

**Maintainers will**:
- Review code for quality and style
- Test on hardware if possible
- Provide feedback or request changes
- Merge when approved

**Response to feedback**:
- Address all comments
- Push updates to same branch
- Mark conversations as resolved
- Be patient and collaborative

---

## Development Best Practices

### Version Control

**Do**:
- Commit often with clear messages
- Keep commits focused (one logical change)
- Pull from upstream before starting work
- Rebase if needed to keep history clean

**Don't**:
- Commit generated files (binaries, Debug/, build/)
- Mix unrelated changes in one commit
- Push to main branch directly

### Code Quality

**Do**:
- Use meaningful variable names
- Extract magic numbers to named constants
- Keep functions focused (single responsibility)
- Handle errors gracefully

**Don't**:
- Copy-paste code (refactor into function)
- Leave commented-out code
- Use Hungarian notation excessively
- Ignore compiler warnings

### Testing

**Do**:
- Test on real hardware before submitting
- Verify with multiple CAN tools if available
- Check edge cases (min/max values)
- Document test results

**Don't**:
- Assume it works without testing
- Test only in ideal conditions
- Skip regression testing

---

## Community

### Getting Help

- **GitHub Discussions**: General questions, ideas
- **GitHub Issues**: Bug reports, feature requests
- **Pull Requests**: Code contributions

### Mentoring

**New contributors**: Don't hesitate to ask questions!

**Experienced contributors**: Help others learn

---

## License

By contributing, you agree that your contributions will be licensed under the same license as the project (see LICENSE file).

---

## Recognition

Contributors will be acknowledged in:
- CHANGELOG.md (per release)
- README.md (major contributors)
- Git commit history (always)

Thank you for contributing! 🚗⚡

---

**Questions?** Open a GitHub Discussion or contact the maintainers.
