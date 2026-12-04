main.exe: build
	cmake --build build
build:
	cmake -S . -B build
debug:
	(cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug) \
	&& (cmake --build build)
g git:
	git add .
	git commit -m "sync"
	git push
d doc:
	doxygen docs/Doxyfile
	$(MAKE) -C docs/latex
	cp docs/latex/refman.pdf docs/documentation.pdf

graph:
	dot -Tps graph/graph.dot -o graph/graph.ps
	magick graph/graph.ps graph/graph.jpg
r:
	build/Automata
c:
	rm -rf build
