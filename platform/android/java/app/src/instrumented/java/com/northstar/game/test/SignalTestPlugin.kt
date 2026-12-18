package com.northstar.game.test

import org.northstarengine.northstar.Northstar
import org.northstarengine.northstar.plugin.NorthstarPlugin
import org.northstarengine.northstar.plugin.SignalInfo
import org.northstarengine.northstar.plugin.UsedByNorthstar

class SignalTestPlugin(northstar: Northstar) : NorthstarPlugin(northstar) {

	companion object {
		private val EMISSION_TEST_SIGNAL = SignalInfo("emission_test_signal")
		private val LAUNCH_TESTS_SIGNAL = SignalInfo("launch_tests", java.lang.Boolean::class.java, String::class.java)
	}

	override fun getPluginName() = "SignalTestPlugin"

	override fun getPluginSignals(): Set<SignalInfo?> {
		return setOf(
			EMISSION_TEST_SIGNAL,
			LAUNCH_TESTS_SIGNAL
		)
	}

	@UsedByNorthstar
	fun triggerTestSignal1() {
		emitSignal(EMISSION_TEST_SIGNAL)
	}

	@UsedByNorthstar
	fun triggerLaunchTestSignal() {
		emitSignal(LAUNCH_TESTS_SIGNAL, true, "second message")
	}
}
