# GitHub Repository Configuration

## Repository Settings

### General Settings
- **Repository Name**: smart-calendar-management
- **Description**: Full-stack calendar application with C++ backend and modern web interface
- **Visibility**: Public
- **Topics**: `calendar`, `cpp`, `flask`, `web-app`, `full-stack`, `portfolio`

### Branch Protection Rules
- **Main Branch**: Require pull request reviews before merging
- **Require status checks**: Enable CI/CD pipeline checks
- **Require branches to be up to date**: Before merging

### Issues & Projects
- **Enable Issues**: For bug reports and feature requests
- **Enable Projects**: For roadmap tracking
- **Enable Wiki**: For documentation

## GitHub Actions (CI/CD)

Create `.github/workflows/ci.yml`:

```yaml
name: CI/CD Pipeline

on:
  push:
    branches: [ main, develop ]
  pull_request:
    branches: [ main ]

jobs:
  test:
    runs-on: ubuntu-latest
    
    steps:
    - uses: actions/checkout@v3
    
    - name: Set up Python
      uses: actions/setup-python@v4
      with:
        python-version: '3.9'
    
    - name: Install Python dependencies
      run: |
        python -m pip install --upgrade pip
        pip install flask flask-cors pytest
    
    - name: Set up C++
      run: |
        sudo apt-get update
        sudo apt-get install -y build-essential cmake
    
    - name: Build C++ backend
      run: |
        mkdir build && cd build
        cmake ..
        make
    
    - name: Run Python tests
      run: |
        cd backend
        python -m pytest tests/ -v
    
    - name: Test API endpoints
      run: |
        cd backend
        python app.py &
        sleep 5
        curl -f http://localhost:5000/appointments || exit 1
```

## Issue Templates

### Bug Report Template
```markdown
**Bug Description**
A clear description of the bug.

**Steps to Reproduce**
1. Go to '...'
2. Click on '...'
3. See error

**Expected Behavior**
What you expected to happen.

**Screenshots**
If applicable, add screenshots.

**Environment:**
- OS: [e.g. iOS]
- Browser: [e.g. chrome, safari]
- Version: [e.g. 22]
```

### Feature Request Template
```markdown
**Feature Description**
A clear description of the feature.

**Problem Solved**
What problem does this solve?

**Proposed Solution**
How should this be implemented?

**Alternatives**
Any alternative solutions considered?
```

## Pull Request Template

```markdown
## Description
Brief description of changes.

## Type of Change
- [ ] Bug fix
- [ ] New feature
- [ ] Breaking change
- [ ] Documentation update

## Testing
- [ ] Unit tests pass
- [ ] Manual testing completed
- [ ] API endpoints tested

## Screenshots
If UI changes, include screenshots.

## Checklist
- [ ] Code follows project style guidelines
- [ ] Self-review completed
- [ ] Comments added for complex code
- [ ] Documentation updated
```

## Labels

### Type Labels
- `bug` - Something isn't working
- `enhancement` - New feature or request
- `documentation` - Improvements or additions to documentation
- `good first issue` - Good for newcomers
- `help wanted` - Extra attention is needed

### Priority Labels
- `priority-high` - High priority
- `priority-medium` - Medium priority
- `priority-low` - Low priority

### Status Labels
- `in-progress` - Currently being worked on
- `ready-for-review` - Ready for code review
- `blocked` - Blocked by other issues

## Security

### Security Policy
Create `SECURITY.md`:

```markdown
# Security Policy

## Reporting Security Vulnerabilities

If you discover a security vulnerability, please email [your-email] with details.

## Supported Versions

| Version | Supported          |
| ------- | ------------------ |
| 1.0.x   | :white_check_mark: |
| < 1.0   | :x:                |
```

## Community

### Code of Conduct
Create `CODE_OF_CONDUCT.md` based on Contributor Covenant.

### Contributing Guidelines
Create `CONTRIBUTING.md` with:
- Development setup instructions
- Code style guidelines
- Pull request process
- Issue reporting guidelines
