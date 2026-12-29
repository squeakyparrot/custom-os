
Test programs are stored in tests/ 
there are integration and unit tests
we use the unity c framework

for the unit tests, a test orchestrator is provided as a python file in runner/unit.py that recursively discoveres test specifications defined by yaml files in the unit tests directory (tests/unit)

The program is then compiled according to the spec and tested. The binary of the program to be tested is created in the following manner:

if the source is kernel/foo.c it will get turned into build/tests/unity/kernel/foo

to fire up a basic unit test do
make test-unit