# snesrecomp Bugs: Future Tickets

The recomp runs on plain upstream snesrecomp (`framework_pins.txt`, an empty `framework/snesrecomp.patch`). What main does
wrong or lacks for this game is made up in our glue, and written down here: one file per future ticket or pull request.
Where each one stands: [progress.md](progress.md).

A file whose bug is gone keeps its story and says so. A ticket says: what main does, what hardware or MesenCE does, the evidence, what our glue does until then, the fix we
propose, and how to tell that main has it. When main has it, the glue's part is removed in the same commit that moves the
pin: some of them count twice otherwise.

How this differs from the neighbours: [../imperfections/](../imperfections/README.md) is every way the recomp ever
differed from MesenCE, whatever the cause; [../pr/](../pr/README.md) holds the pull requests of the time when we carried a
framework patch.
