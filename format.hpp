#ifndef format_hpp
#define format_hpp

#include "TROOT.h"
#include "TAxis.h"
#include "TCanvas.h"
#include "TGaxis.h"
#include "TGraph.h"
#include "TH1D.h"
#include "TH2D.h"
#include "TMultiGraph.h"
#include "TPad.h"


/***** Define Format Setting Structures *****/

struct axisFormat {
	Bool_t setDecimals;
	Bool_t centerTitle;
	Style_t labelFont;
	Float_t labelSize;
	Float_t labelOffset;
	Style_t titleFont;
	Float_t titleSize;
	Float_t titleOffset;
	Int_t primaryDiv;
	Int_t secondaryDiv;
	Int_t tertiaryDiv;
};

struct paletteFormat {
	Int_t div;
	Double_t margin;
	Double_t width;
};

struct histFormat1D {
	Bool_t setStats;
	Width_t lineWidth;
	Color_t lineColor;
	struct axisFormat xAxisFormat;
	struct axisFormat yAxisFormat;
};

struct histFormat2D {
	Bool_t setStats;
	Width_t lineWidth;
	Color_t lineColor;
	struct axisFormat xAxisFormat;
	struct axisFormat yAxisFormat;
	Double_t paletteMargin;
	Double_t paletteWidth;
	struct axisFormat paletteAxisFormat;
};


/***** Define Font & Print Size Manager Class *****/

class FormatManager {
	
public:
	FormatManager();
	virtual ~FormatManager();
	
private:
	Double_t plot_width;
	Double_t plot_height;
	Double_t unit;
	Double_t dpi;
	
	Width_t line_width;
	Width_t inset_line_width;
	Color_t default_line_color;
	Color_t inset_default_line_color;
	
	Style_t font_style;
	Float_t text_size;
	Float_t number_size;
	Float_t scale_size;
	Float_t inset_text_size;
	Float_t inset_number_size;
	
	Float_t top_margin;
	Float_t bottom_margin;
	Float_t left_margin;
	Float_t right_margin;
	Float_t inset_top_margin;
	Float_t inset_bottom_margin;
	Float_t inset_left_margin;
	Float_t inset_right_margin;
	
	Bool_t log_x_scale;
	Bool_t log_y_scale;
	Bool_t inset_log_x_scale;
	Bool_t inset_log_y_scale;
	
	Bool_t x_axis_decimals;
	Bool_t y_axis_decimals;
	Bool_t x_axis_center_title;
	Bool_t y_axis_center_title;
	
	Bool_t inset_x_axis_decimals;
	Bool_t inset_y_axis_decimals;
	Bool_t inset_x_axis_center_title;
	Bool_t inset_y_axis_center_title;
	
	Float_t x_axis_label_offset;
	Float_t y_axis_label_offset;
	Float_t x_axis_title_offset;
	Float_t y_axis_title_offset;
	Float_t inset_x_axis_label_offset;
	Float_t inset_y_axis_label_offset;
	Float_t inset_x_axis_title_offset;
	Float_t inset_y_axis_title_offset;
	
	Int_t x_axis_primary_div;
	Int_t x_axis_secondary_div;
	Int_t x_axis_tertiary_div;
	Int_t y_axis_primary_div;
	Int_t y_axis_secondary_div;
	Int_t y_axis_tertiary_div;
	
	Int_t inset_x_axis_primary_div;
	Int_t inset_x_axis_secondary_div;
	Int_t inset_x_axis_tertiary_div;
	Int_t inset_y_axis_primary_div;
	Int_t inset_y_axis_secondary_div;
	Int_t inset_y_axis_tertiary_div;
	
	Bool_t palette_axis_decimals;
	Bool_t palette_axis_center_title;
	Float_t palette_axis_label_offset;
	Float_t palette_axis_title_offset;
	Int_t palette_axis_primary_div;
	Int_t palette_axis_secondary_div;
	Int_t palette_axis_tertiary_div;
	
	Bool_t inset_palette_axis_decimals;
	Bool_t inset_palette_axis_center_title;
	Float_t inset_palette_axis_label_offset;
	Float_t inset_palette_axis_title_offset;
	Int_t inset_palette_axis_primary_div;
	Int_t inset_palette_axis_secondary_div;
	Int_t inset_palette_axis_tertiary_div;
	
	//Int_t palette_div;
	Double_t palette_margin;
	Double_t palette_width;
	Double_t inset_palette_margin;
	Double_t inset_palette_width;
	
	Bool_t display_stats;
	Bool_t inset_display_stats;
	
	
	
	
public:
	
	UInt_t PlotWidth() { return plot_width * unit * dpi / 25.4; };
	UInt_t PlotHeight() { return plot_height * unit * dpi / 25.4; };
	
	
	void SetLineWidth(Width_t width) { line_width = width; };
	Width_t LineWidth() { return line_width; };
	void SetInsetLineWidth(Width_t width) { inset_line_width = width; };
	Width_t InsetLineWidth() { return inset_line_width; };
	void SetDefaultLineColor(Color_t color) { default_line_color = color; };
	Color_t DefaultLineColor () { return default_line_color; };
	void SetInsetDefaultLineColor(Color_t color) { inset_default_line_color = color; };
	Color_t InsetDefaultLineColor () { return inset_default_line_color; };
	
	void SetFontStyle(Style_t style) { font_style = style; };
	Style_t FontStyle() { return font_style; };
	
	Double_t DPI() { return dpi;}
	void SetDPI(Double_t value) { dpi = value; };
	Float_t Em() { return dpi / 72; };
	void SetTextSize(Float_t pt_size) { text_size = pt_size; };
	Float_t TextSize() { return text_size * dpi / 72; };
	void SetNumberSize(Float_t pt_size) { number_size = pt_size; };
	Float_t NumberSize() { return number_size * dpi / 72; };
	void SetScaleSize(Float_t pt_size) { scale_size = pt_size; };
	Float_t ScaleSize() { return scale_size * dpi / 72; };
	void SetInsetTextSize(Float_t pt_size) { inset_text_size = pt_size; };
	Float_t InsetTextSize() { return inset_text_size * dpi / 72; };
	void SetInsetNumberSize(Float_t pt_size) { inset_number_size = pt_size; };
	Float_t InsetNumberSize() { return inset_number_size * dpi / 72; };
	
	void SetTopMargin(Float_t margin) { top_margin = margin; };
	Float_t TopMargin() { return top_margin; };
	void SetBottomMargin(Float_t margin) { bottom_margin = margin; };
	Float_t BottomMargin() { return bottom_margin; };
	void SetLeftMargin(Float_t margin) { left_margin = margin; };
	Float_t LeftMargin() { return left_margin; };
	void SetRightMargin(Float_t margin) { right_margin = margin; };
	Float_t RightMargin() { return right_margin; };
	void SetInsetTopMargin(Float_t margin) { inset_top_margin = margin; };
	Float_t InsetTopMargin() { return inset_top_margin; };
	void SetInsetBottomMargin(Float_t margin) { inset_bottom_margin = margin; };
	Float_t InsetBottomMargin() { return inset_bottom_margin; };
	void SetInsetLeftMargin(Float_t margin) { inset_left_margin = margin; };
	Float_t InsetLeftMargin() { return inset_left_margin; };
	void SetInsetRightMargin(Float_t margin) { inset_right_margin = margin; };
	Float_t InsetRightMargin() { return inset_right_margin; };
	
	void SetLogXScale(Bool_t value) { log_x_scale = value; };
	Bool_t LogXScale() { return log_x_scale; };
	void SetLogYScale(Bool_t value) { log_y_scale = value; };
	Bool_t LogYScale() { return log_y_scale; };
	void SetInsetLogXScale(Bool_t value) { inset_log_x_scale = value; };
	Bool_t InsetLogXScale() { return inset_log_x_scale; };
	void SetInsetLogYScale(Bool_t value) { inset_log_y_scale = value; };
	Bool_t InsetLogYScale() { return inset_log_y_scale; };
	
	void SetXAxisDecimals(Bool_t value) { x_axis_decimals = value; };
	Bool_t XAxisDecimals() { return x_axis_decimals; };
	void SetYAxisDecimals(Bool_t value) { y_axis_decimals = value; };
	Bool_t YAxisDecimals() { return y_axis_decimals; };
	void SetXAxisCenterTitle(Bool_t value) { x_axis_center_title = value; };
	Bool_t XAxisCenterTitle() { return x_axis_center_title; };
	void SetYAxisCenterTitle(Bool_t value) { y_axis_center_title = value; };
	Bool_t YAxisCenterTitle() { return y_axis_center_title; };
	
	void SetInsetXAxisDecimals(Bool_t value) { inset_x_axis_decimals = value; };
	Bool_t InsetXAxisDecimals() { return inset_x_axis_decimals; };
	void SetInsetYAxisDecimals(Bool_t value) { inset_y_axis_decimals = value; };
	Bool_t InsetYAxisDecimals() { return inset_y_axis_decimals; };
	void SetInsetXAxisCenterTitle(Bool_t value) { inset_x_axis_center_title = value; };
	Bool_t InsetXAxisCenterTitle() { return inset_x_axis_center_title; };
	void SetInsetYAxisCenterTitle(Bool_t value) { inset_y_axis_center_title = value; };
	Bool_t InsetYAxisCenterTitle() { return inset_y_axis_center_title; };
	
	void SetXAxisLabelOffset(Float_t offset) { x_axis_label_offset = offset; };
	Float_t XAxisLabelOffset() { return x_axis_label_offset; };
	void SetYAxisLabelOffset(Float_t offset) { y_axis_label_offset = offset; };
	Float_t YAxisLabelOffset() { return y_axis_label_offset; };
	void SetXAxisTitleOffset(Float_t offset) { x_axis_title_offset = offset; };
	Float_t XAxisTitleOffset() { return x_axis_title_offset; };
	void SetYAxisTitleOffset(Float_t offset) { y_axis_title_offset = offset; };
	Float_t YAxisTitleOffset() { return y_axis_title_offset; };
	void SetInsetXAxisLabelOffset(Float_t offset) { inset_x_axis_label_offset = offset; };
	Float_t InsetXAxisLabelOffset() { return inset_x_axis_label_offset; };
	void SetInsetYAxisLabelOffset(Float_t offset) { inset_y_axis_label_offset = offset; };
	Float_t InsetYAxisLabelOffset() { return inset_y_axis_label_offset; };
	void SetInsetXAxisTitleOffset(Float_t offset) { inset_x_axis_title_offset = offset; };
	Float_t InsetXAxisTitleOffset() { return inset_x_axis_title_offset; };
	void SetInsetYAxisTitleOffset(Float_t offset) { inset_y_axis_title_offset = offset; };
	Float_t InsetYAxisTitleOffset() { return inset_y_axis_title_offset; };
	
	void SetXAxisPrimaryDiv(Int_t div) { x_axis_primary_div = div; };
	Int_t XAxisPrimaryDiv() { return x_axis_primary_div; };
	void SetXAxisSecondaryDiv(Int_t div) { x_axis_secondary_div = div; };
	Int_t XAxisSecondaryDiv() { return x_axis_secondary_div; };
	void SetXAxisTertiaryDiv(Int_t div) { x_axis_tertiary_div = div; };
	Int_t XAxisTertiaryDiv() { return x_axis_tertiary_div; };
	void SetYAxisPrimaryDiv(Int_t div) { y_axis_primary_div = div; };
	Int_t YAxisPrimaryDiv() { return y_axis_primary_div; };
	void SetYAxisSecondaryDiv(Int_t div) { y_axis_secondary_div = div; };
	Int_t YAxisSecondaryDiv() { return y_axis_secondary_div; };
	void SetYAxisTertiaryDiv(Int_t div) { y_axis_tertiary_div = div; };
	Int_t YAxisTertiaryDiv() { return y_axis_tertiary_div; };
	
	Int_t XAxisNDiv() { return x_axis_primary_div + 100*x_axis_secondary_div + 10000*x_axis_tertiary_div; };
	Int_t YAxisNDiv() { return y_axis_primary_div + 100*y_axis_secondary_div + 10000*y_axis_tertiary_div; };
	
	void SetInsetXAxisPrimaryDiv(Int_t div) { inset_x_axis_primary_div = div; };
	Int_t InsetXAxisPrimaryDiv() { return inset_x_axis_primary_div; };
	void SetInsetXAxisSecondaryDiv(Int_t div) { inset_x_axis_secondary_div = div; };
	Int_t InsetXAxisSecondaryDiv() { return inset_x_axis_secondary_div; };
	void SetInsetXAxisTertiaryDiv(Int_t div) { inset_x_axis_tertiary_div = div; };
	Int_t InsetXAxisTertiaryDiv() { return inset_x_axis_tertiary_div; };
	void SetInsetYAxisPrimaryDiv(Int_t div) { inset_y_axis_primary_div = div; };
	Int_t InsetYAxisPrimaryDiv() { return inset_y_axis_primary_div; };
	void SetInsetYAxisSecondaryDiv(Int_t div) { inset_y_axis_secondary_div = div; };
	Int_t InsetYAxisSecondaryDiv() { return inset_y_axis_secondary_div; };
	void SetInsetYAxisTertiaryDiv(Int_t div) { inset_y_axis_tertiary_div = div; };
	Int_t InsetYAxisTertiaryDiv() { return inset_y_axis_tertiary_div; };
	
	Int_t InsetXAxisNDiv() { return inset_x_axis_primary_div + 100*inset_x_axis_secondary_div + 10000*inset_x_axis_tertiary_div; };
	Int_t InsetYAxisNDiv() { return inset_y_axis_primary_div + 100*inset_y_axis_secondary_div + 10000*inset_y_axis_tertiary_div; };
	
	void SetPaletteAxisDecimals(Bool_t value) { palette_axis_decimals = value; };
	Bool_t PaletteAxisDecimals() { return palette_axis_decimals; };
	void SetPaletteAxisCenterTitle(Bool_t value) { palette_axis_center_title = value; };
	Bool_t PaletteAxisCenterTitle() { return palette_axis_center_title; };
	void SetPaletteAxisLabelOffset(Float_t offset) { palette_axis_label_offset = offset; };
	Float_t PaletteAxisLabelOffset() { return palette_axis_label_offset; };
	void SetPaletteAxisTitleOffset(Float_t offset) { palette_axis_title_offset = offset; };
	Float_t PaletteAxisTitleOffset() { return palette_axis_title_offset; };
	void SetPaletteAxisPrimaryDiv(Int_t div) { palette_axis_primary_div = div; };
	Int_t PaletteAxisPrimaryDiv() { return palette_axis_primary_div; };
	void SetPaletteAxisSecondaryDiv(Int_t div) { palette_axis_secondary_div = div; };
	Int_t PaletteAxisSecondaryDiv() { return palette_axis_secondary_div; };
	void SetPaletteAxisTertiaryDiv(Int_t div) { palette_axis_tertiary_div = div; };
	Int_t PaletteAxisTertiaryDiv() { return palette_axis_tertiary_div; };
	
	void SetInsetPaletteAxisDecimals(Bool_t value) { inset_palette_axis_decimals = value; };
	Bool_t InsetPaletteAxisDecimals() { return inset_palette_axis_decimals; };
	void SetInsetPaletteAxisCenterTitle(Bool_t value) { inset_palette_axis_center_title = value; };
	Bool_t InsetPaletteAxisCenterTitle() { return inset_palette_axis_center_title; };
	void SetInsetPaletteAxisLabelOffset(Float_t offset) { inset_palette_axis_label_offset = offset; };
	Float_t InsetPaletteAxisLabelOffset() { return inset_palette_axis_label_offset; };
	void SetInsetPaletteAxisTitleOffset(Float_t offset) { inset_palette_axis_title_offset = offset; };
	Float_t InsetPaletteAxisTitleOffset() { return inset_palette_axis_title_offset; };
	void SetInsetPaletteAxisPrimaryDiv(Int_t div) { inset_palette_axis_primary_div = div; };
	Int_t InsetPaletteAxisPrimaryDiv() { return inset_palette_axis_primary_div; };
	void SetInsetPaletteAxisSecondaryDiv(Int_t div) { inset_palette_axis_secondary_div = div; };
	Int_t InsetPaletteAxisSecondaryDiv() { return inset_palette_axis_secondary_div; };
	void SetInsetPaletteAxisTertiaryDiv(Int_t div) { inset_palette_axis_tertiary_div = div; };
	Int_t InsetPaletteAxisTertiaryDiv() { return inset_palette_axis_tertiary_div; };
	
	//void SetPaletteDiv(Int_t div) { palette_div = div; };
	//Int_t PaletteDiv() { return palette_div; };
	void SetPaletteMargin(Double_t margin) { palette_margin = margin; };
	Double_t PaletteMargin() { return palette_margin * dpi / 72; };
	void SetPaletteWidth(Double_t width) { palette_width = width; };
	Double_t PaletteWidth() { return palette_width * dpi / 72; };
	void SetInsetPaletteMargin(Double_t margin) { inset_palette_margin = margin; };
	Double_t InsetPaletteMargin() { return inset_palette_margin * dpi / 72; };
	void SetInsetPaletteWidth(Double_t width) { inset_palette_width = width; };
	Double_t InsetPaletteWidth() { return inset_palette_width * dpi / 72; };
	
	void SetDisplayStats(Bool_t value) { display_stats = value; };
	Bool_t DisplayStats() { return display_stats; };
	void SetInsetDisplayStats(Bool_t value) { inset_display_stats = value; };
	Bool_t InsetDisplayStats() { return inset_display_stats; };
	
	
	
	TCanvas *GenerateCanvas(const char *name);
	TPad *GenerateInset(const char *name, Double_t xlow, Double_t ylow, Double_t xup, Double_t yup);
	
	struct axisFormat XAxisFormat();
	struct axisFormat YAxisFormat();
	struct axisFormat PaletteAxisFormat();
	//struct paletteFormat PaletteFormat();
	struct histFormat1D HistFormat1D();
	struct histFormat2D HistFormat2D();
	struct axisFormat InsetXAxisFormat();
	struct axisFormat InsetYAxisFormat();
	struct axisFormat InsetPaletteAxisFormat();
	//struct paletteFormat InsetPaletteFormat();
	struct histFormat1D InsetHistFormat1D();
	struct histFormat2D InsetHistFormat2D();
	
	static struct axisFormat DefaultXAxisFormat();
	static struct axisFormat DefaultYAxisFormat();
	static struct axisFormat DefaultPaletteAxisFormat();
	//static struct paletteFormat DefaultPaletteFormat();
	static struct histFormat1D DefaultHistFormat1D();
	static struct histFormat2D DefaultHistFormat2D();
	static struct axisFormat DefaultInsetXAxisFormat();
	static struct axisFormat DefaultInsetYAxisFormat();
	static struct axisFormat DefaultInsetPaletteAxisFormat();
	//static struct paletteFormat DefaultInsetPaletteFormat();
	static struct histFormat1D DefaultInsetHistFormat1D();
	static struct histFormat2D DefaultInsetHistFormat2D();
	
	void FormatTH1D(TH1D *hist, const char *x_axis_title=NULL, const char *y_axis_title=NULL);
	void FormatTH2D(TH2D *hist, const char *x_axis_title, const char *y_axis_title);
	void FormatTGraph(TGraph *graph, const char *x_axis_title, const char *y_axis_title);
	void FormatTMultiGraph(TMultiGraph *mgraph, const char *x_axis_title, const char *y_axis_title, Bool_t all_line_colors=kFALSE, Bool_t all_line_widths=kTRUE);
	
	static void FormatTAxis(TAxis *axis, const char *title, axisFormat format);
	static void FormatTGaxis(TGaxis *axis, const char *title, axisFormat format);
	
};




/***** Define Default Histogram Formatting Settings *****/
/*
struct axisFormat default_xaxis_format = {	kTRUE,			// setDecimals
	kTRUE,			// centerTitle
	font_style,		// labelFont
	number_size,	// labelSize
	0.005,			// labelOffset
	font_style,		// titleFont
	text_size,		// titleSize
	1.0				// titleOffset
};

struct axisFormat default_yaxis_format = {	kTRUE,			// setDecimals
	kTRUE,			// centerTitle
	font_style,		// labelFont
	number_size,	// labelSize
	0.01,			// labelOffset
	font_style,		// titleFont
	text_size,		// titleSize
	1.125			// titleOffset
};

struct histFormat default_hist_format = {kFALSE, line_width, kBlue+2, default_xaxis_format, default_yaxis_format};
*/


/***** Define Default Inset Histogram Formatting Settings *****/

/*
struct axisFormat default_inset_xaxis_format = {	kTRU
	font_style,			// labelFont
	inset_number_size,	// labelSize
	0.005,				// labelOffset
	font_style,			// titleFont
	inset_text_size,	// titleSize
	2.25					// titleOffset
};

struct axisFormat default_inset_yaxis_format = {	kTRUE,				// setDecimals
	kTRUE,				// centerTitle
	font_style,			// labelFont
	inset_number_size,	// labelSize
	0.01,				// labelOffset
	font_style,			// titleFont
	inset_text_size,	// titleSize
	1.85					// titleOffset
};

struct histFormat default_inset_hist_format = {kFALSE, inset_line_width, kBlue+2, default_inset_xaxis_format, default_inset_yaxis_format};
*/


#endif