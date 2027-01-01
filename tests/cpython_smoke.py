"""Smoke test proving that the CLI is executing the linked CPython runtime."""
import sys

assert sys.implementation.name == "cpython", sys.implementation.name
assert sys.version_info >= (3, 8), sys.version
print("CPython runtime OK:", sys.version.split()[0])
