CODE_DIR = report
SLIDES_DIR = slides
RELEASE_DIR = release

REPORT_MAIN = $(CODE_DIR)/report.tex
SLIDES_PPTX = $(SLIDES_DIR)/slides.pptx

REPORT_PDF = $(RELEASE_DIR)/report.pdf
SLIDES_PDF = $(RELEASE_DIR)/slides.pdf

COMPRESSOR = ./compress.sh

LIBREOFFICE = libreoffice
LATEX = pdflatex
LATEX_FLAGS = -interaction=nonstopmode -halt-on-error -file-line-error

all: $(REPORT_PDF) $(SLIDES_PDF)

$(REPORT_PDF): $(REPORT_MAIN) $(wildcard $(CODE_DIR)/*.tex) $(wildcard $(CODE_DIR)/images/*)
	@mkdir -p $(RELEASE_DIR)
	cd $(CODE_DIR) && $(LATEX) $(LATEX_FLAGS) report.tex
	cd $(CODE_DIR) && $(LATEX) $(LATEX_FLAGS) report.tex
	@mv $(CODE_DIR)/report.pdf $(REPORT_PDF)
	chmod +x $(COMPRESSOR)
	$(COMPRESSOR) $(REPORT_PDF)
	rm -f $(RELEASE_DIR)/*.backup

$(SLIDES_PDF): $(SLIDES_PPTX)
	$(LIBREOFFICE) --headless --convert-to pdf --outdir $(RELEASE_DIR) $(SLIDES_PPTX)
	chmod +x $(COMPRESSOR)
	$(COMPRESSOR) $(SLIDES_PDF)
	rm -f $(RELEASE_DIR)/*.backup

clean:
	rm -rf $(RELEASE_DIR)
	cd $(CODE_DIR) && rm -f *.aux *.log *.out *.toc *.gz report.pdf

.PHONY: all clean

