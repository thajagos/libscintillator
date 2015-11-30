#include "format.hpp"


#define DEFAULT_PLOT_WIDTH					4.0
#define DEFAULT_PLOT_HEIGHT					3.0
#define DEFAULT_UNIT						25.4
#define DEFAULT_DPI							300

#define DEFAULT_LINE_WIDTH					3
#define DEFAULT_INSET_LINE_WIDTH			3
#define DEFAULT_LINE_COLOR					kBlue+2
#define DEFAULT_INSET_LINE_COLOR			kBlue+2

#define DEFAULT_FONT_STYLE					133		// 133 for Times & 43 for Helvetica
#define DEFAULT_TEXT_SIZE					14.0
#define DEFAULT_NUMBER_SIZE					14.0
#define DEFAULT_SCALE_SIZE					14.0
#define DEFAULT_INSET_TEXT_SIZE				10.0
#define DEFAULT_INSET_NUMBER_SIZE			10.0

#define DEFAULT_TOP_MARGIN					0.05
#define DEFAULT_BOTTOM_MARGIN				0.15
#define DEFAULT_LEFT_MARGIN					0.15
#define DEFAULT_RIGHT_MARGIN				0.1
#define DEFAULT_INSET_TOP_MARGIN			0.05
#define DEFAULT_INSET_BOTTOM_MARGIN			0.25
#define DEFAULT_INSET_LEFT_MARGIN			0.25
#define DEFAULT_INSET_RIGHT_MARGIN			0.075

#define DEFAULT_LOG_X_SCALE					kFALSE
#define DEFAULT_LOG_Y_SCALE					kFALSE
#define DEFAULT_INSET_LOG_X_SCALE			kFALSE
#define DEFAULT_INSET_LOG_Y_SCALE			kFALSE

#define DEFAULT_X_AXIS_DECIMALS				kTRUE
#define DEFAULT_Y_AXIS_DECIMALS				kTRUE
#define DEFAULT_X_AXIS_CENTER_TITLE			kTRUE
#define DEFAULT_Y_AXIS_CENTER_TITLE			kTRUE

#define DEFAULT_INSET_X_AXIS_DECIMALS		kTRUE
#define DEFAULT_INSET_Y_AXIS_DECIMALS		kTRUE
#define DEFAULT_INSET_X_AXIS_CENTER_TITLE	kTRUE
#define DEFAULT_INSET_Y_AXIS_CENTER_TITLE	kTRUE

#define DEFAULT_X_AXIS_LABEL_OFFSET			0.005
#define DEFAULT_Y_AXIS_LABEL_OFFSET			0.01
#define DEFAULT_X_AXIS_TITLE_OFFSET			1.0
#define DEFAULT_Y_AXIS_TITLE_OFFSET			1.125
#define DEFAULT_INSET_X_AXIS_LABEL_OFFSET	0.005
#define DEFAULT_INSET_Y_AXIS_LABEL_OFFSET	0.01
#define DEFAULT_INSET_X_AXIS_TITLE_OFFSET	2.25
#define DEFAULT_INSET_Y_AXIS_TITLE_OFFSET	1.85

#define DEFAULT_X_AXIS_PRIMARY_DIV			5
#define DEFAULT_X_AXIS_SECONDARY_DIV		2
#define DEFAULT_X_AXIS_TERTIARY_DIV			5
#define DEFAULT_Y_AXIS_PRIMARY_DIV			5
#define DEFAULT_Y_AXIS_SECONDARY_DIV		2
#define DEFAULT_Y_AXIS_TERTIARY_DIV			5

#define DEFAULT_INSET_X_AXIS_PRIMARY_DIV	5
#define DEFAULT_INSET_X_AXIS_SECONDARY_DIV	2
#define DEFAULT_INSET_X_AXIS_TERTIARY_DIV	5
#define DEFAULT_INSET_Y_AXIS_PRIMARY_DIV	5
#define DEFAULT_INSET_Y_AXIS_SECONDARY_DIV	2
#define DEFAULT_INSET_Y_AXIS_TERTIARY_DIV	5

#define DEFAULT_PALETTE_AXIS_DECIMALS		kTRUE
#define DEFAULT_PALETTE_AXIS_CENTER_TITLE	kTRUE
#define DEFAULT_PALETTE_AXIS_LABEL_OFFSET	0.005
#define DEFAULT_PALETTE_AXIS_TITLE_OFFSET	1.0
#define DEFAULT_PALETTE_AXIS_PRIMARY_DIV	5
#define DEFAULT_PALETTE_AXIS_SECONDARY_DIV	0
#define DEFAULT_PALETTE_AXIS_TERTIARY_DIV	0

#define DEFAULT_INSET_PALETTE_AXIS_DECIMALS			kTRUE
#define DEFAULT_INSET_PALETTE_AXIS_CENTER_TITLE		kTRUE
#define DEFAULT_INSET_PALETTE_AXIS_LABEL_OFFSET		0.005
#define DEFAULT_INSET_PALETTE_AXIS_TITLE_OFFSET		1.0
#define DEFAULT_INSET_PALETTE_AXIS_PRIMARY_DIV		5
#define DEFAULT_INSET_PALETTE_AXIS_SECONDARY_DIV	0
#define DEFAULT_INSET_PALETTE_AXIS_TERTIARY_DIV		0

#define DEFAULT_PALETTE_MARGIN				3
#define DEFAULT_PALETTE_WIDTH				10
#define DEFAULT_INSET_PALETTE_MARGIN		5
#define DEFAULT_INSET_PALETTE_WIDTH			20

#define DEFAULT_DISPLAY_STATS				kFALSE
#define DEFAULT_INSET_DISPLAY_STATS			kFALSE


FormatManager::FormatManager() :
	plot_width(DEFAULT_PLOT_WIDTH),
	plot_height(DEFAULT_PLOT_HEIGHT),
	unit(DEFAULT_UNIT),
	dpi(DEFAULT_DPI),
	
	line_width(DEFAULT_LINE_WIDTH),
	inset_line_width(DEFAULT_INSET_LINE_WIDTH),
	default_line_color(DEFAULT_LINE_COLOR),
	inset_default_line_color(DEFAULT_INSET_LINE_COLOR),
	
	font_style(DEFAULT_FONT_STYLE),
	text_size(DEFAULT_TEXT_SIZE),
	number_size(DEFAULT_NUMBER_SIZE),
	scale_size(DEFAULT_SCALE_SIZE),
	inset_text_size(DEFAULT_INSET_TEXT_SIZE),
	inset_number_size(DEFAULT_INSET_NUMBER_SIZE),
	
	top_margin(DEFAULT_TOP_MARGIN),
	bottom_margin(DEFAULT_BOTTOM_MARGIN),
	left_margin(DEFAULT_LEFT_MARGIN),
	right_margin(DEFAULT_RIGHT_MARGIN),
	inset_top_margin(DEFAULT_INSET_TOP_MARGIN),
	inset_bottom_margin(DEFAULT_INSET_BOTTOM_MARGIN),
	inset_left_margin(DEFAULT_INSET_LEFT_MARGIN),
	inset_right_margin(DEFAULT_INSET_RIGHT_MARGIN),
	
	log_x_scale(DEFAULT_LOG_X_SCALE),
	log_y_scale(DEFAULT_LOG_Y_SCALE),
	inset_log_x_scale(DEFAULT_INSET_LOG_X_SCALE),
	inset_log_y_scale(DEFAULT_INSET_LOG_Y_SCALE),
	
	x_axis_decimals(DEFAULT_X_AXIS_DECIMALS),
	y_axis_decimals(DEFAULT_Y_AXIS_DECIMALS),
	x_axis_center_title(DEFAULT_X_AXIS_CENTER_TITLE),
	y_axis_center_title(DEFAULT_Y_AXIS_CENTER_TITLE),
	
	inset_x_axis_decimals(DEFAULT_INSET_X_AXIS_DECIMALS),
	inset_y_axis_decimals(DEFAULT_INSET_Y_AXIS_DECIMALS),
	inset_x_axis_center_title(DEFAULT_INSET_X_AXIS_CENTER_TITLE),
	inset_y_axis_center_title(DEFAULT_INSET_Y_AXIS_CENTER_TITLE),
	
	x_axis_label_offset(DEFAULT_X_AXIS_LABEL_OFFSET),
	y_axis_label_offset(DEFAULT_Y_AXIS_LABEL_OFFSET),
	x_axis_title_offset(DEFAULT_X_AXIS_TITLE_OFFSET),
	y_axis_title_offset(DEFAULT_Y_AXIS_TITLE_OFFSET),
	inset_x_axis_label_offset(DEFAULT_INSET_X_AXIS_LABEL_OFFSET),
	inset_y_axis_label_offset(DEFAULT_INSET_Y_AXIS_LABEL_OFFSET),
	inset_x_axis_title_offset(DEFAULT_INSET_X_AXIS_TITLE_OFFSET),
	inset_y_axis_title_offset(DEFAULT_INSET_Y_AXIS_TITLE_OFFSET),
	
	x_axis_primary_div(DEFAULT_X_AXIS_PRIMARY_DIV),
	x_axis_secondary_div(DEFAULT_X_AXIS_SECONDARY_DIV),
	x_axis_tertiary_div(DEFAULT_X_AXIS_TERTIARY_DIV),
	y_axis_primary_div(DEFAULT_Y_AXIS_PRIMARY_DIV),
	y_axis_secondary_div(DEFAULT_Y_AXIS_SECONDARY_DIV),
	y_axis_tertiary_div(DEFAULT_Y_AXIS_TERTIARY_DIV),
	
	inset_x_axis_primary_div(DEFAULT_INSET_X_AXIS_PRIMARY_DIV),
	inset_x_axis_secondary_div(DEFAULT_INSET_X_AXIS_SECONDARY_DIV),
	inset_x_axis_tertiary_div(DEFAULT_INSET_X_AXIS_TERTIARY_DIV),
	inset_y_axis_primary_div(DEFAULT_INSET_Y_AXIS_PRIMARY_DIV),
	inset_y_axis_secondary_div(DEFAULT_INSET_Y_AXIS_SECONDARY_DIV),
	inset_y_axis_tertiary_div(DEFAULT_INSET_Y_AXIS_TERTIARY_DIV),
	
	palette_axis_decimals(DEFAULT_PALETTE_AXIS_DECIMALS),
	palette_axis_center_title(DEFAULT_PALETTE_AXIS_CENTER_TITLE),
	palette_axis_label_offset(DEFAULT_PALETTE_AXIS_LABEL_OFFSET),
	palette_axis_title_offset(DEFAULT_PALETTE_AXIS_TITLE_OFFSET),
	palette_axis_primary_div(DEFAULT_PALETTE_AXIS_PRIMARY_DIV),
	palette_axis_secondary_div(DEFAULT_PALETTE_AXIS_SECONDARY_DIV),
	palette_axis_tertiary_div(DEFAULT_PALETTE_AXIS_TERTIARY_DIV),
	
	inset_palette_axis_decimals(DEFAULT_INSET_PALETTE_AXIS_DECIMALS),
	inset_palette_axis_center_title(DEFAULT_INSET_PALETTE_AXIS_CENTER_TITLE),
	inset_palette_axis_label_offset(DEFAULT_INSET_PALETTE_AXIS_LABEL_OFFSET),
	inset_palette_axis_title_offset(DEFAULT_INSET_PALETTE_AXIS_TITLE_OFFSET),
	inset_palette_axis_primary_div(DEFAULT_INSET_PALETTE_AXIS_PRIMARY_DIV),
	inset_palette_axis_secondary_div(DEFAULT_INSET_PALETTE_AXIS_SECONDARY_DIV),
	inset_palette_axis_tertiary_div(DEFAULT_INSET_PALETTE_AXIS_TERTIARY_DIV),
	
	//palette_div(DEFAULT_PALETTE_DIV),
	palette_margin(DEFAULT_PALETTE_MARGIN),
	palette_width(DEFAULT_PALETTE_WIDTH),
	inset_palette_margin(DEFAULT_INSET_PALETTE_MARGIN),
	inset_palette_width(DEFAULT_INSET_PALETTE_WIDTH),
	
	display_stats(DEFAULT_DISPLAY_STATS),
	inset_display_stats(DEFAULT_INSET_DISPLAY_STATS) {
	// Empty
}

FormatManager::~FormatManager() {
	// Empty
}

TCanvas *FormatManager::GenerateCanvas(const char *name) {
	
	// Create & format a new canvas
	TCanvas *canvas = new TCanvas(name, name, this->PlotWidth() + 20, this->PlotHeight() + 41);
	canvas->SetCanvasSize(this->PlotWidth(), this->PlotHeight());
	canvas->SetTopMargin(top_margin);
	canvas->SetBottomMargin(bottom_margin);
	canvas->SetLeftMargin(left_margin);
	canvas->SetRightMargin(right_margin);
	if (log_x_scale) {
		canvas->SetLogy();
	}
	if (log_y_scale) {
		canvas->SetLogy();
	}
	
	return canvas;
}

TPad *FormatManager::GenerateInset(const char *name, Double_t xlow, Double_t ylow, Double_t xup, Double_t yup) {
	
	// Create & format a new pad
	TPad *inset = new TPad(name, name, xlow, ylow, xup, yup);
	inset->SetTopMargin(inset_top_margin);
	inset->SetBottomMargin(inset_bottom_margin);
	inset->SetLeftMargin(inset_left_margin);
	inset->SetRightMargin(inset_right_margin);
	if (inset_log_x_scale) {
		inset->SetLogx();
	}
	if (inset_log_y_scale) {
		inset->SetLogy();
	}
	
	return inset;
}

struct axisFormat FormatManager::XAxisFormat() {
	
	return { 
		x_axis_decimals,		// setDecimals
		x_axis_center_title,	// centerTitle
		font_style,				// labelFont
		NumberSize(),			// labelSize
		x_axis_label_offset,	// labelOffset
		font_style,				// titleFont
		TextSize(),				// titleSize
		x_axis_title_offset,	// titleOffset
		x_axis_primary_div,		// primaryDiv
		x_axis_secondary_div,	// secondaryDiv
		x_axis_tertiary_div		// tertiaryDiv
	};
}

struct axisFormat FormatManager::YAxisFormat() {
	
	return { 
		y_axis_decimals,		// setDecimals
		y_axis_center_title,	// centerTitle
		font_style,				// labelFont
		NumberSize(),			// labelSize
		y_axis_label_offset,	// labelOffset
		font_style,				// titleFont
		TextSize(),				// titleSize
		y_axis_title_offset,	// titleOffset
		y_axis_primary_div,		// primaryDiv
		y_axis_secondary_div,	// secondaryDiv
		y_axis_tertiary_div		// tertiaryDiv
	};
}

struct axisFormat FormatManager::PaletteAxisFormat() {
	
	return { 
		palette_axis_decimals,			// setDecimals
		palette_axis_center_title,		// centerTitle
		font_style,						// labelFont
		NumberSize(),					// labelSize
		palette_axis_label_offset,		// labelOffset
		font_style,						// titleFont
		TextSize(),						// titleSize
		palette_axis_title_offset,		// titleOffset
		palette_axis_primary_div,		// primaryDiv
		palette_axis_secondary_div,		// secondaryDiv
		palette_axis_tertiary_div		// tertiaryDiv
	};
}

struct histFormat1D FormatManager::HistFormat1D() {
	
	return { 
		display_stats,			// setStats
		line_width,				// lineWidth
		default_line_color,		// lineColor
		XAxisFormat(),			// xAxisFormat
		YAxisFormat()			// yAxisFormat
	};
}

struct histFormat2D FormatManager::HistFormat2D() {
	
	return { 
		display_stats,				// setStats
		line_width,					// lineWidth
		default_line_color,			// lineColor
		XAxisFormat(),				// xAxisFormat
		YAxisFormat(),				// yAxisFormat
		PaletteMargin(),			// paletteMargin
		PaletteWidth(),				// paletteWidth
		PaletteAxisFormat()			// paletteAxisFormat
	};
}

struct axisFormat FormatManager::InsetXAxisFormat() {
	
	return { 
		inset_x_axis_decimals,				// setDecimals
		inset_x_axis_center_title,			// centerTitle
		font_style,							// labelFont
		InsetNumberSize(),					// labelSize
		inset_x_axis_label_offset,			// labelOffset
		font_style,							// titleFont
		InsetTextSize(),					// titleSize
		inset_x_axis_title_offset,			// titleOffset
		inset_x_axis_primary_div,			// primaryDiv
		inset_x_axis_secondary_div,			// secondaryDiv
		inset_x_axis_tertiary_div			// tertiaryDiv
	};
}

struct axisFormat FormatManager::InsetYAxisFormat() {
	
	return { 
		inset_y_axis_decimals,				// setDecimals
		inset_y_axis_center_title,			// centerTitle
		font_style,							// labelFont
		InsetNumberSize(),					// labelSize
		inset_y_axis_label_offset,			// labelOffset
		font_style,							// titleFont
		InsetTextSize(),					// titleSize
		inset_y_axis_title_offset,			// titleOffset
		inset_y_axis_primary_div,			// primaryDiv
		inset_y_axis_secondary_div,			// secondaryDiv
		inset_y_axis_tertiary_div			// tertiaryDiv
	};
}

struct axisFormat FormatManager::InsetPaletteAxisFormat() {
	
	return { 
		inset_palette_axis_decimals,			// setDecimals
		inset_palette_axis_center_title,		// centerTitle
		font_style,								// labelFont
		InsetNumberSize(),						// labelSize
		inset_palette_axis_label_offset,		// labelOffset
		font_style,								// titleFont
		InsetTextSize(),						// titleSize
		inset_palette_axis_title_offset,		// titleOffset
		inset_palette_axis_primary_div,			// primaryDiv
		inset_palette_axis_secondary_div,		// secondaryDiv
		inset_palette_axis_tertiary_div			// tertiaryDiv
	};
}

struct histFormat1D FormatManager::InsetHistFormat1D() {
	
	return { 
		inset_display_stats,		// setStats
		inset_line_width,			// lineWidth
		inset_default_line_color,	// lineColor
		InsetXAxisFormat(),			// xAxisFormat
		InsetYAxisFormat()			// yAxisFormat
	};
}

struct histFormat2D FormatManager::InsetHistFormat2D() {
	
	return { 
		inset_display_stats,				// setStats
		inset_line_width,					// lineWidth
		inset_default_line_color,			// lineColor
		InsetXAxisFormat(),					// xAxisFormat
		InsetYAxisFormat(),					// yAxisFormat
		InsetPaletteMargin(),				// paletteMargin
		InsetPaletteWidth(),				// paletteWidth
		InsetPaletteAxisFormat()			// paletteAxisFormat
	};
}

struct axisFormat FormatManager::DefaultXAxisFormat() {
	
	return { 
		DEFAULT_X_AXIS_DECIMALS,						// setDecimals
		DEFAULT_X_AXIS_CENTER_TITLE,					// centerTitle
		DEFAULT_FONT_STYLE,								// labelFont
		DEFAULT_NUMBER_SIZE * DEFAULT_DPI / 72,			// labelSize
		DEFAULT_X_AXIS_LABEL_OFFSET,					// labelOffset
		DEFAULT_FONT_STYLE,								// titleFont
		DEFAULT_TEXT_SIZE * DEFAULT_DPI / 72,			// titleSize
		DEFAULT_X_AXIS_TITLE_OFFSET,					// titleOffset
		DEFAULT_X_AXIS_PRIMARY_DIV,						// primaryDiv
		DEFAULT_X_AXIS_SECONDARY_DIV,					// secondaryDiv
		DEFAULT_X_AXIS_TERTIARY_DIV						// tertiaryDiv
	};
}

struct axisFormat FormatManager::DefaultYAxisFormat() {
	
	return { 
		DEFAULT_Y_AXIS_DECIMALS,						// setDecimals
		DEFAULT_Y_AXIS_CENTER_TITLE,					// centerTitle
		DEFAULT_FONT_STYLE,								// labelFont
		DEFAULT_NUMBER_SIZE * DEFAULT_DPI / 72,			// labelSize
		DEFAULT_Y_AXIS_LABEL_OFFSET,					// labelOffset
		DEFAULT_FONT_STYLE,								// titleFont
		DEFAULT_TEXT_SIZE * DEFAULT_DPI / 72,			// titleSize
		DEFAULT_Y_AXIS_TITLE_OFFSET,					// titleOffset
		DEFAULT_Y_AXIS_PRIMARY_DIV,						// primaryDiv
		DEFAULT_Y_AXIS_SECONDARY_DIV,					// secondaryDiv
		DEFAULT_Y_AXIS_TERTIARY_DIV						// tertiaryDiv
	};
}

struct axisFormat FormatManager::DefaultPaletteAxisFormat() {
	
	return {
		DEFAULT_PALETTE_AXIS_DECIMALS,					// setDecimals
		DEFAULT_PALETTE_AXIS_CENTER_TITLE,				// centerTitle
		DEFAULT_FONT_STYLE,								// labelFont
		DEFAULT_NUMBER_SIZE * DEFAULT_DPI / 72,			// labelSize
		DEFAULT_PALETTE_AXIS_LABEL_OFFSET,				// labelOffset
		DEFAULT_FONT_STYLE,								// titleFont
		DEFAULT_TEXT_SIZE * DEFAULT_DPI / 72,			// titleSize
		DEFAULT_PALETTE_AXIS_TITLE_OFFSET,				// titleOffset
		DEFAULT_PALETTE_AXIS_PRIMARY_DIV,				// primaryDiv
		DEFAULT_PALETTE_AXIS_SECONDARY_DIV,				// secondaryDiv
		DEFAULT_PALETTE_AXIS_TERTIARY_DIV				// tertiaryDiv
	};
}

struct histFormat1D FormatManager::DefaultHistFormat1D() {
	
	return { 
		DEFAULT_DISPLAY_STATS,			// setStats
		DEFAULT_LINE_WIDTH,				// lineWidth
		DEFAULT_LINE_COLOR,				// lineColor
		DefaultXAxisFormat(),			// xAxisFormat
		DefaultYAxisFormat()			// yAxisFormat
	};
}

struct histFormat2D FormatManager::DefaultHistFormat2D() {
	
	return { 
		DEFAULT_DISPLAY_STATS,						// setStats
		DEFAULT_LINE_WIDTH,							// lineWidth
		DEFAULT_LINE_COLOR,							// lineColor
		DefaultXAxisFormat(),						// xAxisFormat
		DefaultYAxisFormat(),						// yAxisFormat
		DEFAULT_PALETTE_MARGIN * DEFAULT_DPI / 72,	// paletteMargin
		DEFAULT_PALETTE_WIDTH * DEFAULT_DPI / 72,	// paleteWidth
		DefaultPaletteAxisFormat()					// paletteAxisFormat
	};
}

struct axisFormat FormatManager::DefaultInsetXAxisFormat() {
	
	return { 
		DEFAULT_INSET_X_AXIS_DECIMALS,					// setDecimals
		DEFAULT_INSET_X_AXIS_CENTER_TITLE,				// centerTitle
		DEFAULT_FONT_STYLE,								// labelFont
		DEFAULT_INSET_NUMBER_SIZE * DEFAULT_DPI / 72,	// labelSize
		DEFAULT_INSET_X_AXIS_LABEL_OFFSET,				// labelOffset
		DEFAULT_FONT_STYLE,								// titleFont
		DEFAULT_INSET_TEXT_SIZE * DEFAULT_DPI / 72,		// titleSize
		DEFAULT_INSET_X_AXIS_TITLE_OFFSET,				// titleOffset
		DEFAULT_INSET_X_AXIS_PRIMARY_DIV,				// primaryDiv
		DEFAULT_INSET_X_AXIS_SECONDARY_DIV,				// secondaryDiv
		DEFAULT_INSET_X_AXIS_TERTIARY_DIV				// tertiaryDiv
	};
}

struct axisFormat FormatManager::DefaultInsetYAxisFormat() {
	
	return { 
		DEFAULT_Y_AXIS_DECIMALS,						// setDecimals
		DEFAULT_Y_AXIS_CENTER_TITLE,					// centerTitle
		DEFAULT_FONT_STYLE,								// labelFont
		DEFAULT_INSET_NUMBER_SIZE * DEFAULT_DPI / 72,	// labelSize
		DEFAULT_INSET_Y_AXIS_LABEL_OFFSET,				// labelOffset
		DEFAULT_FONT_STYLE,								// titleFont
		DEFAULT_INSET_TEXT_SIZE * DEFAULT_DPI / 72,		// titleSize
		DEFAULT_INSET_Y_AXIS_TITLE_OFFSET,				// titleOffset
		DEFAULT_INSET_Y_AXIS_PRIMARY_DIV,				// primaryDiv
		DEFAULT_INSET_Y_AXIS_SECONDARY_DIV,				// secondaryDiv
		DEFAULT_INSET_Y_AXIS_TERTIARY_DIV				// tertiaryDiv
	};
}

struct axisFormat FormatManager::DefaultInsetPaletteAxisFormat() {
	
	return {
		DEFAULT_INSET_PALETTE_AXIS_DECIMALS,			// setDecimals
		DEFAULT_INSET_PALETTE_AXIS_CENTER_TITLE,		// centerTitle
		DEFAULT_FONT_STYLE,								// labelFont
		DEFAULT_INSET_NUMBER_SIZE * DEFAULT_DPI / 72,	// labelSize
		DEFAULT_INSET_PALETTE_AXIS_LABEL_OFFSET,		// labelOffset
		DEFAULT_FONT_STYLE,								// titleFont
		DEFAULT_INSET_TEXT_SIZE * DEFAULT_DPI / 72,		// titleSize
		DEFAULT_INSET_PALETTE_AXIS_TITLE_OFFSET,		// titleOffset
		DEFAULT_INSET_PALETTE_AXIS_PRIMARY_DIV,			// primaryDiv
		DEFAULT_INSET_PALETTE_AXIS_SECONDARY_DIV,		// secondaryDiv
		DEFAULT_INSET_PALETTE_AXIS_TERTIARY_DIV			// tertiaryDiv
	};
}

struct histFormat1D FormatManager::DefaultInsetHistFormat1D() {
	
	return { 
		DEFAULT_INSET_DISPLAY_STATS,		// setStats
		DEFAULT_INSET_LINE_WIDTH,			// lineWidth
		DEFAULT_INSET_LINE_COLOR,			// lineColor
		DefaultInsetXAxisFormat(),			// xAxisFormat
		DefaultInsetYAxisFormat()			// yAxisFormat
	};
}

struct histFormat2D FormatManager::DefaultInsetHistFormat2D() {
	
	return { 
		DEFAULT_INSET_DISPLAY_STATS,						// setStats
		DEFAULT_INSET_LINE_WIDTH,							// lineWidth
		DEFAULT_INSET_LINE_COLOR,							// lineColor
		DefaultInsetXAxisFormat(),							// xAxisFormat
		DefaultInsetYAxisFormat(),							// yAxisFormat
		DEFAULT_INSET_PALETTE_MARGIN * DEFAULT_DPI / 72,	// paletteMargin
		DEFAULT_INSET_PALETTE_WIDTH * DEFAULT_DPI / 72,		// paletteWidth
		DefaultInsetPaletteAxisFormat()						// paletteAxisFormat
	};
}

void FormatManager::FormatTH1D(TH1D *hist, const char *x_axis_title, const char *y_axis_title) {
	
	hist->SetStats(display_stats);
	hist->SetLineWidth(line_width);
	hist->SetLineColor(default_line_color);
	
	// Format the X Axis
	if (x_axis_title != NULL) {
		hist->GetXaxis()->SetTitle(x_axis_title);
	}
	hist->GetXaxis()->SetDecimals(x_axis_decimals);
	hist->GetXaxis()->CenterTitle(x_axis_center_title);
	hist->GetXaxis()->SetLabelFont(font_style);
	hist->GetXaxis()->SetLabelSize(NumberSize());
	hist->GetXaxis()->SetLabelOffset(x_axis_label_offset);
	hist->GetXaxis()->SetTitleFont(font_style);
	hist->GetXaxis()->SetTitleSize(TextSize());
	hist->GetXaxis()->SetTitleOffset(x_axis_title_offset);
	hist->GetXaxis()->SetNdivisions(x_axis_primary_div + 100*x_axis_secondary_div + 10000*x_axis_tertiary_div,kTRUE);
	
	// Format the Y Axis
	if (y_axis_title != NULL) {
		hist->GetYaxis()->SetTitle(y_axis_title);
	}
	hist->GetYaxis()->SetDecimals(y_axis_decimals);
	hist->GetYaxis()->CenterTitle(y_axis_center_title);
	hist->GetYaxis()->SetLabelFont(font_style);
	hist->GetYaxis()->SetLabelSize(NumberSize());
	hist->GetYaxis()->SetLabelOffset(y_axis_label_offset);
	hist->GetYaxis()->SetTitleFont(font_style);
	hist->GetYaxis()->SetTitleSize(TextSize());
	hist->GetYaxis()->SetTitleOffset(y_axis_title_offset);
	hist->GetYaxis()->SetNdivisions(y_axis_primary_div + 100*y_axis_secondary_div + 10000*y_axis_tertiary_div,kTRUE);
	
}

void FormatManager::FormatTH2D(TH2D *hist, const char *x_axis_title, const char *y_axis_title) {
	
	hist->SetStats(display_stats);
	hist->SetLineWidth(line_width);
	hist->SetLineColor(default_line_color);
	
	// Format the X Axis
	if (x_axis_title != NULL) {
		hist->GetXaxis()->SetTitle(x_axis_title);
	}
	hist->GetXaxis()->SetDecimals(x_axis_decimals);
	hist->GetXaxis()->CenterTitle(x_axis_center_title);
	hist->GetXaxis()->SetLabelFont(font_style);
	hist->GetXaxis()->SetLabelSize(NumberSize());
	hist->GetXaxis()->SetLabelOffset(x_axis_label_offset);
	hist->GetXaxis()->SetTitleFont(font_style);
	hist->GetXaxis()->SetTitleSize(TextSize());
	hist->GetXaxis()->SetTitleOffset(x_axis_title_offset);
	hist->GetXaxis()->SetNdivisions(x_axis_primary_div + 100*x_axis_secondary_div + 10000*x_axis_tertiary_div,kTRUE);
	
	// Format the Y Axis
	if (y_axis_title != NULL) {
		hist->GetYaxis()->SetTitle(y_axis_title);
	}
	hist->GetYaxis()->SetDecimals(y_axis_decimals);
	hist->GetYaxis()->CenterTitle(y_axis_center_title);
	hist->GetYaxis()->SetLabelFont(font_style);
	hist->GetYaxis()->SetLabelSize(NumberSize());
	hist->GetYaxis()->SetLabelOffset(y_axis_label_offset);
	hist->GetYaxis()->SetTitleFont(font_style);
	hist->GetYaxis()->SetTitleSize(TextSize());
	hist->GetYaxis()->SetTitleOffset(y_axis_title_offset);
	hist->GetYaxis()->SetNdivisions(y_axis_primary_div + 100*y_axis_secondary_div + 10000*y_axis_tertiary_div,kTRUE);
	
}

void FormatManager::FormatTGraph(TGraph *graph, const char *x_axis_title, const char *y_axis_title) {
	
	graph->SetLineWidth(line_width);
	graph->SetLineColor(default_line_color);
	
	// Format the X Axis
	graph->GetXaxis()->SetTitle(x_axis_title);
	graph->GetXaxis()->SetDecimals(x_axis_decimals);
	graph->GetXaxis()->CenterTitle(x_axis_center_title);
	graph->GetXaxis()->SetLabelFont(font_style);
	graph->GetXaxis()->SetLabelSize(NumberSize());
	graph->GetXaxis()->SetLabelOffset(x_axis_label_offset);
	graph->GetXaxis()->SetTitleFont(font_style);
	graph->GetXaxis()->SetTitleSize(TextSize());
	graph->GetXaxis()->SetTitleOffset(x_axis_title_offset);
	graph->GetXaxis()->SetNdivisions(x_axis_primary_div + 100*x_axis_secondary_div + 10000*x_axis_tertiary_div,kTRUE);
	
	// Format the Y Axis
	graph->GetYaxis()->SetTitle(y_axis_title);
	graph->GetYaxis()->SetDecimals(y_axis_decimals);
	graph->GetYaxis()->CenterTitle(y_axis_center_title);
	graph->GetYaxis()->SetLabelFont(font_style);
	graph->GetYaxis()->SetLabelSize(NumberSize());
	graph->GetYaxis()->SetLabelOffset(y_axis_label_offset);
	graph->GetYaxis()->SetTitleFont(font_style);
	graph->GetYaxis()->SetTitleSize(TextSize());
	graph->GetYaxis()->SetTitleOffset(y_axis_title_offset);
	graph->GetYaxis()->SetNdivisions(y_axis_primary_div + 100*y_axis_secondary_div + 10000*y_axis_tertiary_div,kTRUE);
	
}

void FormatManager::FormatTMultiGraph(TMultiGraph *mgraph, const char *x_axis_title, const char *y_axis_title, Bool_t all_line_colors, Bool_t all_line_widths) {
	
	// Format each TGraph stored in graph
	TIter next(mgraph->GetListOfGraphs());
	TGraph *graph;
	while ((graph = (TGraph *) next())) {
		if (all_line_colors == kTRUE) {
			graph->SetLineColor(default_line_color);
		}
		if (all_line_widths == kTRUE) {
			graph->SetLineWidth(line_width);
		}
	}
	
	mgraph->Paint("AL");
	
	// Format the X Axis
	mgraph->GetXaxis()->SetTitle(x_axis_title);
	mgraph->GetXaxis()->SetDecimals(x_axis_decimals);
	mgraph->GetXaxis()->CenterTitle(x_axis_center_title);
	mgraph->GetXaxis()->SetLabelFont(font_style);
	mgraph->GetXaxis()->SetLabelSize(NumberSize());
	mgraph->GetXaxis()->SetLabelOffset(x_axis_label_offset);
	mgraph->GetXaxis()->SetTitleFont(font_style);
	mgraph->GetXaxis()->SetTitleSize(TextSize());
	mgraph->GetXaxis()->SetTitleOffset(x_axis_title_offset);
	mgraph->GetXaxis()->SetNdivisions(x_axis_primary_div + 100*x_axis_secondary_div + 10000*x_axis_tertiary_div,kTRUE);
	
	// Format the Y Axis
	mgraph->GetYaxis()->SetTitle(y_axis_title);
	mgraph->GetYaxis()->SetDecimals(y_axis_decimals);
	mgraph->GetYaxis()->CenterTitle(y_axis_center_title);
	mgraph->GetYaxis()->SetLabelFont(font_style);
	mgraph->GetYaxis()->SetLabelSize(NumberSize());
	mgraph->GetYaxis()->SetLabelOffset(y_axis_label_offset);
	mgraph->GetYaxis()->SetTitleFont(font_style);
	mgraph->GetYaxis()->SetTitleSize(TextSize());
	mgraph->GetYaxis()->SetTitleOffset(y_axis_title_offset);
	mgraph->GetYaxis()->SetNdivisions(y_axis_primary_div + 100*y_axis_secondary_div + 10000*y_axis_tertiary_div,kTRUE);
	
}

void FormatManager::FormatTAxis(TAxis *axis, const char *title, axisFormat format) {
	
	axis->SetTitle(title);
	axis->SetDecimals(format.setDecimals);
	axis->CenterTitle(format.centerTitle);
	axis->SetLabelFont(format.labelFont);
	axis->SetLabelSize(format.labelSize);
	axis->SetLabelOffset(format.labelOffset);
	axis->SetTitleFont(format.titleFont);
	axis->SetTitleSize(format.titleSize);
	axis->SetTitleOffset(format.titleOffset);
	axis->SetNdivisions(format.primaryDiv + 100*format.secondaryDiv + 10000*format.tertiaryDiv, kTRUE);
	
}

void FormatManager::FormatTGaxis(TGaxis *axis, const char *title, axisFormat format) {
	
	axis->SetTitle(title);
	axis->SetDecimals(format.setDecimals);
	axis->CenterTitle(format.centerTitle);
	axis->SetLabelFont(format.labelFont);
	axis->SetLabelSize(format.labelSize);
	axis->SetLabelOffset(format.labelOffset);
	axis->SetTitleFont(format.titleFont);
	axis->SetTitleSize(format.titleSize);
	axis->SetTitleOffset(format.titleOffset);
	axis->SetNdivisions(format.primaryDiv + 100*format.secondaryDiv + 10000*format.tertiaryDiv);
	
}