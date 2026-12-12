class_name GaeaEditorUtils

const PARAM_TEXT_COLOR := Color("cdbff0")
const PARAM_BG_COLOR := Color("bfbfbf1a")
const CODE_TEXT_COLOR := Color("da8a95")
const CODE_BG_COLOR := Color("8080801a")

const GAEA_MATERIAL_HINT := "Resource used to tell GaeaRenderers what to place."
const GAEA_MATERIAL_GRADIENT_HINT := "Resource that maps values from 0.0-1.0 to certain GaeaMaterials."


static func get_formatted_text(unformatted_text: String) -> String:
	var param_regex = RegEx.new()
	param_regex.compile("\\[param ([^\\]]+)\\]")
	var param_bg_html := PARAM_BG_COLOR.to_html(true)
	var param_text_html := PARAM_TEXT_COLOR.to_html(true)
	var code_bg_html := CODE_BG_COLOR.to_html(true)
	var code_text_html := CODE_TEXT_COLOR.to_html(true)

	return (
		param_regex
		.sub(unformatted_text,
			"[bgcolor=%s][color=%s]$1[/color][/bgcolor]" % [param_bg_html, param_text_html],
			true
		)
		.replace("GaeaMaterial ", "[hint=%s]GaeaMaterial[/hint] " % GAEA_MATERIAL_HINT)
		.replace(
			"GradientGaeaMaterial ", "[hint=%s]GradientGaeaMaterial[/hint] " % GAEA_MATERIAL_GRADIENT_HINT
		)
		.replace(
			"[code]", "[bgcolor=%s][color=%s][code]" % [code_bg_html, code_text_html]
		)
		.replace("[/code]", "[/code][/color][/bgcolor]")
	)
