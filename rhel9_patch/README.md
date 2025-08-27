# Temporary patch for lc3tools on EWS (RHEL 9)

EWS has been upgraded to RHEL 9, while `lc3tools` was built for RHEL 8. This
patch provides a temporary workaround for the resulting issues.

Important:
- Do not modify this patch. If you have issues, reach out to course staff via
EdStem.
- Do not copy and paste it manually.
- You must merge this patch into your Git repository the same way you merge a
Machine Problem (MP), as described on the course
[webpage](https://courses.grainger.illinois.edu/ece220/fa2025/pages/toolchain/git/setup/#retrieve_assignments).
- Before merging, ensure your Git repository is set up as described in the same
document. This patch might be modified in the future.
- You must source this patch in your `bash` or `zsh` shell whenever
you use programs from `lc3tools`. To do this, run the following
command in this directory:
```bash
source ./patch1.sh
```

