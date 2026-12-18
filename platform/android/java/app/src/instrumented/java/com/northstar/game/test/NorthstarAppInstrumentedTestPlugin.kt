/**************************************************************************/
/*  NorthstarAppInstrumentedTestPlugin.kt                                     */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             NORTHSTAR ENGINE                               */
/*                        https://northstarengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Northstar Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

package com.northstar.game.test

import android.util.Log
import android.widget.Toast
import org.northstarengine.northstar.Northstar
import org.northstarengine.northstar.plugin.NorthstarPlugin
import org.northstarengine.northstar.plugin.UsedByNorthstar
import org.northstarengine.northstar.plugin.SignalInfo
import java.util.concurrent.ConcurrentHashMap
import java.util.concurrent.CountDownLatch
import java.util.concurrent.TimeUnit

/**
 * [NorthstarPlugin] used to drive instrumented tests.
 */
class NorthstarAppInstrumentedTestPlugin(northstar: Northstar) : NorthstarPlugin(northstar) {

	companion object {
		private val TAG = NorthstarAppInstrumentedTestPlugin::class.java.simpleName
		private const val MAIN_LOOP_STARTED_LATCH_KEY = "main_loop_started_latch"
		private const val ENGINE_TERMINATING_LATCH_KEY = "engine_terminating_latch"

		private const val JAVACLASSWRAPPER_TESTS = "javaclasswrapper_tests"
		private const val FILE_ACCESS_TESTS = "file_access_tests"
		private const val PLUGIN_SIGNAL_TESTS = "android_plugin_signal_tests"

		private val LAUNCH_TESTS_SIGNAL = SignalInfo("launch_tests", String::class.java)
		private val UPDATE_QUIT_ON_GO_BACK_SIGNAL = SignalInfo("update_quit_on_go_back", java.lang.Boolean::class.java)

		private val SIGNALS = setOf(
			LAUNCH_TESTS_SIGNAL,
			UPDATE_QUIT_ON_GO_BACK_SIGNAL
		)
	}

	private val testResults = ConcurrentHashMap<String, Result<Any>>()
	private val latches = ConcurrentHashMap<String, CountDownLatch>()

	init {
		// Add a countdown latch that is triggered when `onNorthstarMainLoopStarted` is fired.
		// This will be used by tests to wait until the engine is ready.
		latches[MAIN_LOOP_STARTED_LATCH_KEY] = CountDownLatch(1)
		// Add a countdown latch that is triggered when the engine terminates.
		latches[ENGINE_TERMINATING_LATCH_KEY] = CountDownLatch(1)
	}

	override fun getPluginName() = "NorthstarAppInstrumentedTestPlugin"

	override fun getPluginSignals() = SIGNALS

	override fun onNorthstarMainLoopStarted() {
		super.onNorthstarMainLoopStarted()
		latches.remove(MAIN_LOOP_STARTED_LATCH_KEY)?.countDown()
	}

	override fun onNorthstarTerminating() {
		super.onNorthstarTerminating()
		latches.remove(ENGINE_TERMINATING_LATCH_KEY)?.countDown()
	}

	/**
	 * Used by the instrumented test to wait until the Northstar main loop is up and running.
	 */
	internal fun waitForNorthstarMainLoopStarted() {
		// Wait on the CountDownLatch for `onNorthstarMainLoopStarted`
		try {
			latches[MAIN_LOOP_STARTED_LATCH_KEY]?.await()
		} catch (e: InterruptedException) {
			Log.e(TAG, "Unable to wait for Northstar main loop started event.", e)
		}
	}

	internal fun waitForEngineTermination(timeoutInMs: Long) {
		// Wait on the CountDownLatch for `onNorthstarTerminating`.
		try {
			latches[ENGINE_TERMINATING_LATCH_KEY]?.await(timeoutInMs, TimeUnit.MILLISECONDS)
		} catch (e: InterruptedException) {
			Log.e(TAG, "Unable to wait for engine termination event.", e)
		}
	}

	internal fun updateQuitOnGoBack(quitOnGoBack: Boolean) {
		emitSignal(UPDATE_QUIT_ON_GO_BACK_SIGNAL, quitOnGoBack)
	}

	/**
	 * This launches the JavaClassWrapper tests, and wait until the tests are complete before returning.
	 */
	internal fun runJavaClassWrapperTests(): Result<Any>? {
		return launchTests(JAVACLASSWRAPPER_TESTS)
	}

	/**
	 * Launches the FileAccess tests, and wait until the tests are complete before returning.
	 */
	internal fun runFileAccessTests(): Result<Any>? {
		return launchTests(FILE_ACCESS_TESTS)
	}

	internal fun runPluginSignalTests(): Result<Any>? {
		return launchTests(PLUGIN_SIGNAL_TESTS)
	}

	private fun launchTests(testLabel: String): Result<Any>? {
		val latch = latches.getOrPut(testLabel) { CountDownLatch(1) }
		emitSignal(LAUNCH_TESTS_SIGNAL, testLabel)
		return try {
			latch.await()
			val result = testResults.remove(testLabel)
			result
		} catch (e: InterruptedException) {
			Log.e(TAG, "Unable to wait for completion for $testLabel", e)
			null
		}
	}

	/**
	 * Callback invoked from gdscript when the tests are completed.
	 */
	@UsedByNorthstar
	fun onTestsCompleted(testLabel: String, passes: Int, failures: Int) {
		Log.d(TAG, "$testLabel tests completed")
		val result = if (failures == 0) {
			Result.success(passes)
		} else {
			Result.failure(AssertionError("$failures tests failed!"))
		}

		completeTest(testLabel, result)
	}

	@UsedByNorthstar
	fun onTestsFailed(testLabel: String, failureMessage: String) {
		Log.d(TAG, "$testLabel tests failed")
		val result: Result<Any> = Result.failure(AssertionError(failureMessage))
		completeTest(testLabel, result)
	}

	private fun completeTest(testKey: String, result: Result<Any>) {
		testResults[testKey] = result
		latches.remove(testKey)?.countDown()
	}

	@UsedByNorthstar
	fun helloWorld() {
		runOnHostThread {
			Toast.makeText(activity, "Toast from Android plugin", Toast.LENGTH_LONG).show()
			Log.v(pluginName, "Hello World")
		}
	}
}
