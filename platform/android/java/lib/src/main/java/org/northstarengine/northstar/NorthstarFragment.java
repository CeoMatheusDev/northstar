/**************************************************************************/
/*  NorthstarFragment.java                                                    */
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

package org.northstarengine.northstar;

import org.northstarengine.northstar.error.Error;
import org.northstarengine.northstar.plugin.NorthstarPlugin;
import org.northstarengine.northstar.utils.BenchmarkUtils;

import android.content.Context;
import android.content.Intent;
import android.content.res.Configuration;
import android.os.Bundle;
import android.text.TextUtils;
import android.util.Log;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.FrameLayout;

import androidx.annotation.CallSuper;
import androidx.annotation.NonNull;
import androidx.annotation.Nullable;
import androidx.fragment.app.Fragment;

import java.util.Collections;
import java.util.List;
import java.util.Set;

/**
 * Base fragment for Android apps intending to use Northstar for part of the app's UI.
 */
public class NorthstarFragment extends Fragment implements NorthstarHost {
	private static final String TAG = NorthstarFragment.class.getSimpleName();

	private FrameLayout northstarContainerLayout;

	@Nullable
	private NorthstarHost parentHost;
	private Northstar northstar;

	@Override
	public Northstar getNorthstar() {
		return northstar;
	}

	@Override
	public void onAttach(@NonNull Context context) {
		super.onAttach(context);
		if (getParentFragment() instanceof NorthstarHost) {
			parentHost = (NorthstarHost)getParentFragment();
		} else if (getActivity() instanceof NorthstarHost) {
			parentHost = (NorthstarHost)getActivity();
		}
	}

	@Override
	public void onDetach() {
		if (northstarContainerLayout != null && northstarContainerLayout.getParent() != null) {
			Log.d(TAG, "Cleaning up Northstar container layout during detach.");
			((ViewGroup)northstarContainerLayout.getParent()).removeView(northstarContainerLayout);
		}

		super.onDetach();
		parentHost = null;
	}

	@CallSuper
	@Override
	public void onConfigurationChanged(Configuration newConfig) {
		super.onConfigurationChanged(newConfig);
		northstar.onConfigurationChanged(newConfig);
	}

	@CallSuper
	@Override
	public void onActivityResult(int requestCode, int resultCode, Intent data) {
		super.onActivityResult(requestCode, resultCode, data);
		northstar.onActivityResult(requestCode, resultCode, data);
	}

	@CallSuper
	@Override
	public void onRequestPermissionsResult(int requestCode, String[] permissions, int[] grantResults) {
		super.onRequestPermissionsResult(requestCode, permissions, grantResults);
		northstar.onRequestPermissionsResult(requestCode, permissions, grantResults);
	}

	@Override
	public void onCreate(Bundle icicle) {
		BenchmarkUtils.beginBenchmarkMeasure("Startup", "NorthstarFragment::onCreate");
		super.onCreate(icicle);

		if (parentHost != null) {
			northstar = parentHost.getNorthstar();
		}
		if (northstar == null) {
			northstar = Northstar.getInstance(requireContext());
		}
		performEngineInitialization();
		BenchmarkUtils.endBenchmarkMeasure("Startup", "NorthstarFragment::onCreate");
	}

	private void performEngineInitialization() {
		try {
			if (!northstar.initEngine(this, getCommandLine(), getHostPlugins(northstar))) {
				throw new IllegalStateException("Unable to initialize Northstar engine");
			}

			northstarContainerLayout = northstar.onInitRenderView(this);
			if (northstarContainerLayout == null) {
				throw new IllegalStateException("Unable to initialize engine render view");
			}
		} catch (Exception e) {
			Log.e(TAG, "Engine initialization failed", e);
			final String errorMessage = TextUtils.isEmpty(e.getMessage())
					? getString(R.string.error_engine_setup_message)
					: e.getMessage();
			northstar.alert(errorMessage, getString(R.string.text_error_title), northstar::destroyAndKillProcess);
		}
	}

	@Override
	public View onCreateView(@NonNull LayoutInflater inflater, ViewGroup container, Bundle icicle) {
		if (northstarContainerLayout != null && northstarContainerLayout.getParent() != null) {
			Log.w(TAG, "Northstar container layout already has a parent, removing it.");
			((ViewGroup)northstarContainerLayout.getParent()).removeView(northstarContainerLayout);
		}

		return northstarContainerLayout;
	}

	@Override
	public void onDestroy() {
		if (northstarContainerLayout != null && northstarContainerLayout.getParent() != null) {
			Log.w(TAG, "Removing Northstar container layout from parent during destruction.");
			((ViewGroup)northstarContainerLayout.getParent()).removeView(northstarContainerLayout);
		}

		northstar.onDestroy(this);
		super.onDestroy();
	}

	@Override
	public void onPause() {
		super.onPause();
		northstar.onPause(this);
	}

	@Override
	public void onStop() {
		super.onStop();
		northstar.onStop(this);
	}

	@Override
	public void onStart() {
		super.onStart();
		northstar.onStart(this);
	}

	@Override
	public void onResume() {
		super.onResume();
		northstar.onResume(this);
	}

	public void onBackPressed() {
		northstar.onBackPressed();
	}

	@CallSuper
	@Override
	public List<String> getCommandLine() {
		return parentHost != null ? parentHost.getCommandLine() : Collections.emptyList();
	}

	@CallSuper
	@Override
	public void onNorthstarSetupCompleted() {
		if (parentHost != null) {
			parentHost.onNorthstarSetupCompleted();
		}
	}

	@CallSuper
	@Override
	public void onNorthstarMainLoopStarted() {
		if (parentHost != null) {
			parentHost.onNorthstarMainLoopStarted();
		}
	}

	@Override
	public void onNorthstarForceQuit(Northstar instance) {
		if (parentHost != null) {
			parentHost.onNorthstarForceQuit(instance);
		}
	}

	@Override
	public boolean onNorthstarForceQuit(int northstarInstanceId) {
		return parentHost != null && parentHost.onNorthstarForceQuit(northstarInstanceId);
	}

	@Override
	public void onNorthstarRestartRequested(Northstar instance) {
		if (parentHost != null) {
			parentHost.onNorthstarRestartRequested(instance);
		}
	}

	@Override
	public int onNewNorthstarInstanceRequested(String[] args) {
		if (parentHost != null) {
			return parentHost.onNewNorthstarInstanceRequested(args);
		}
		return -1;
	}

	@Override
	@CallSuper
	public Set<NorthstarPlugin> getHostPlugins(Northstar engine) {
		if (parentHost != null) {
			return parentHost.getHostPlugins(engine);
		}
		return Collections.emptySet();
	}

	@Override
	public Error signApk(@NonNull String inputPath, @NonNull String outputPath, @NonNull String keystorePath, @NonNull String keystoreUser, @NonNull String keystorePassword) {
		if (parentHost != null) {
			return parentHost.signApk(inputPath, outputPath, keystorePath, keystoreUser, keystorePassword);
		}
		return Error.ERR_UNAVAILABLE;
	}

	@Override
	public Error verifyApk(@NonNull String apkPath) {
		if (parentHost != null) {
			return parentHost.verifyApk(apkPath);
		}
		return Error.ERR_UNAVAILABLE;
	}

	@Override
	public boolean supportsFeature(String featureTag) {
		if (parentHost != null) {
			return parentHost.supportsFeature(featureTag);
		}
		return false;
	}

	@Override
	public void onEditorWorkspaceSelected(String workspace) {
		if (parentHost != null) {
			parentHost.onEditorWorkspaceSelected(workspace);
		}
	}

	@Override
	public void showEditorGameDock() {
		if (parentHost != null) {
			parentHost.showEditorGameDock();
		}
	}

	@Override
	public void onDistractionFreeModeChanged(Boolean enabled) {
		if (parentHost != null) {
			parentHost.onDistractionFreeModeChanged(enabled);
		}
	}

	@Override
	public BuildProvider getBuildProvider() {
		if (parentHost != null) {
			return parentHost.getBuildProvider();
		}
		return null;
	}
}
