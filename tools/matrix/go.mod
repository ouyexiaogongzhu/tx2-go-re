module tx2/tools/matrix

go 1.25.0

require (
	gopkg.in/yaml.v3 v3.0.1
	tx2 v0.0.0
)

replace (
	tx2 => ../../src
	gopkg.in/yaml.v3 => ./vendor/gopkg.in/yaml.v3
)