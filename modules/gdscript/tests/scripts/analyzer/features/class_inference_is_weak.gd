# https://github.com/northstarengine/northstar/issues/43503

var test_var = null


func test():
	print(test_var.x)


func _init():
	test_var = Vector3()
