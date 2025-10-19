# process_id_finder

# Process PID Finder using NtQuerySystemInformation (C++)

This project demonstrates how to retrieve the **Process ID (PID)** of a target process (e.g., `notepad.exe`) by calling the low-level Windows Native API function **`NtQuerySystemInformation`** from `ntdll.dll`.

The code dynamically allocates memory to handle variable system information sizes and iterates through all active processes to find the one matching the specified name.

---

## ⚙️ Features

- Uses undocumented Windows Native API (`NtQuerySystemInformation`)
- Retrieves and parses system process information directly from `ntdll.dll`
- Finds the PID of a target process (case-insensitive search)
- Lightweight — no external dependencies

---

## How It Works

1. Loads `ntdll.dll` and resolves the address of `NtQuerySystemInformation`.
2. Calls `NtQuerySystemInformation(SystemProcessInformation)` to retrieve all running processes.
3. Iterates through each entry and compares the image name with the target.
4. Returns the corresponding Process ID if found.

---

## Example Output

```bash
PID: 6428
```
