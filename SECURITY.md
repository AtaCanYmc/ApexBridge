# Security policy

## Reporting a vulnerability

Do not report security vulnerabilities in public issues or pull requests. Email [atacanymc@gmail.com](mailto:atacanymc@gmail.com) with a description, affected version or commit, and steps to reproduce. Do not include live credentials or access tokens in the report.

The repository has no published response-time commitment. The maintainer will review reports as time permits.

## Scope and security notes

ApexBridge connects to `apex.oracle.com` over port `443` and sends a Bearer token when one is configured. The caller supplies the Arduino `Client`; the caller is responsible for configuring TLS certificate validation. Do not disable certificate validation in applications using this library.

The repository does not publish a formal version support policy. Include the affected version or commit when reporting an issue.
