package com.dishii.soh;

import android.content.SharedPreferences;
import android.graphics.Color;
import android.graphics.drawable.GradientDrawable;
import android.view.MotionEvent;
import android.view.View;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.SeekBar;
import android.widget.TextView;
import java.util.LinkedHashMap;
import java.util.Map;

public class TouchLayoutEditor {
    private final MainActivity activity;
    private final View overlayView;
    private final SharedPreferences prefs;
    private final Map<String, View> items = new LinkedHashMap<>();
    private final Map<String, String> names = new LinkedHashMap<>();
    private final Map<String, Button> rebindableButtons = new LinkedHashMap<>();

    private static final int[] BIND_CODES = {
        ControllerButtons.BUTTON_A, ControllerButtons.BUTTON_B,
        ControllerButtons.BUTTON_X, ControllerButtons.BUTTON_Y,
        ControllerButtons.BUTTON_LB, ControllerButtons.BUTTON_RB,
        ControllerButtons.AXIS_LT, ControllerButtons.AXIS_RT,
        ControllerButtons.BUTTON_START, ControllerButtons.BUTTON_BACK
    };
    private static final String[] BIND_LABELS = {
        "A", "B", "X", "Y", "L", "R", "Z", "ZR", "Start", "Back"
    };

    private String selectedKey = null;
    private boolean isEditing = false;

    public TouchLayoutEditor(MainActivity activity, View overlayView, SharedPreferences prefs) {
        this.activity = activity;
        this.overlayView = overlayView;
        this.prefs = prefs;
    }

    public void registerView(String key, String label, View v, boolean rebindable) {
        if (v == null) return;
        items.put(key, v);
        names.put(key, label);
        if (rebindable && v instanceof Button) {
            rebindableButtons.put(key, (Button) v);
        }
    }
    public void applySavedLayout() {
        for (Map.Entry<String, View> e : items.entrySet()) {
            String k = e.getKey();
            View v = e.getValue();
            if (prefs.contains("tle_tx_" + k)) v.setTranslationX(prefs.getFloat("tle_tx_" + k, 0f));
            if (prefs.contains("tle_ty_" + k)) v.setTranslationY(prefs.getFloat("tle_ty_" + k, 0f));
            float sc = prefs.getFloat("tle_sc_" + k, 1.0f);
            v.setScaleX(sc);
            v.setScaleY(sc);
            v.setAlpha(prefs.getFloat("tle_al_" + k, 1.0f));
        }
        for (Map.Entry<String, Button> e : rebindableButtons.entrySet()) {
            String k = e.getKey();
            if (prefs.contains("tle_bind_" + k)) {
                int idx = prefs.getInt("tle_bind_" + k, 0);
                if (idx >= 0 && idx < BIND_CODES.length) {
                    e.getValue().setText(BIND_LABELS[idx]);
                    activity.rebindTouchButton(e.getValue(), BIND_CODES[idx]);
                }
            }
        }
    }

    public void openEditor() {
        isEditing = true;
        LinearLayout panel = overlayView.findViewById(R.id.touch_editor_panel);
        TextView label = overlayView.findViewById(R.id.editor_selected_label);
        SeekBar scaleSeek = overlayView.findViewById(R.id.editor_scale_seek);
        SeekBar alphaSeek = overlayView.findViewById(R.id.editor_alpha_seek);
        Button rebindBtn = overlayView.findViewById(R.id.editor_rebind_btn);
        Button resetBtn = overlayView.findViewById(R.id.editor_reset_btn);
        Button doneBtn = overlayView.findViewById(R.id.editor_done_btn);

        panel.setVisibility(View.VISIBLE);
        rebindBtn.setVisibility(View.GONE);

        for (Map.Entry<String, View> e : items.entrySet()) {
            final String k = e.getKey();
            final View v = e.getValue();
            v.setVisibility(View.VISIBLE);
            v.setOnTouchListener(new View.OnTouchListener() {
                float dX, dY;
                @Override
                public boolean onTouch(View view, MotionEvent event) {
                    if (!isEditing) return false;
                    if (event.getAction() == MotionEvent.ACTION_DOWN) {
                        selectedKey = k;
                        dX = view.getX() - event.getRawX();
                        dY = view.getY() - event.getRawY();
                        label.setText(names.get(k));
                        scaleSeek.setProgress(Math.round((view.getScaleX() - 0.5f) * 100f));
                        alphaSeek.setProgress(Math.round((view.getAlpha() - 0.15f) * 100f));
                        if (rebindableButtons.containsKey(k)) {
                            rebindBtn.setVisibility(View.VISIBLE);
                            rebindBtn.setText("Кнопка: " + rebindableButtons.get(k).getText());
                        } else {
                            rebindBtn.setVisibility(View.GONE);
                        }
                    } else if (event.getAction() == MotionEvent.ACTION_MOVE) {
                        view.setX(event.getRawX() + dX);
                        view.setY(event.getRawY() + dY);
                        prefs.edit().putFloat("tle_tx_" + k, view.getTranslationX())
                                    .putFloat("tle_ty_" + k, view.getTranslationY()).apply();
                    }
                    return true;
                }
            });
        }

        scaleSeek.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            public void onProgressChanged(SeekBar s, int p, boolean u) {
                if (selectedKey == null) return;
                float sc = 0.5f + (p / 100f);
                View v = items.get(selectedKey);
                v.setScaleX(sc); v.setScaleY(sc);
                prefs.edit().putFloat("tle_sc_" + selectedKey, sc).apply();
            }
            public void onStartTrackingTouch(SeekBar s) {}
            public void onStopTrackingTouch(SeekBar s) {}
        });

        alphaSeek.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            public void onProgressChanged(SeekBar s, int p, boolean u) {
                if (selectedKey == null) return;
                float al = 0.15f + (p / 100f);
                items.get(selectedKey).setAlpha(al);
                prefs.edit().putFloat("tle_al_" + selectedKey, al).apply();
            }
            public void onStartTrackingTouch(SeekBar s) {}
            public void onStopTrackingTouch(SeekBar s) {}
        });

        rebindBtn.setOnClickListener(v -> {
            if (selectedKey == null || !rebindableButtons.containsKey(selectedKey)) return;
            int next = (prefs.getInt("tle_bind_" + selectedKey, 0) + 1) % BIND_CODES.length;
            prefs.edit().putInt("tle_bind_" + selectedKey, next).apply();
            Button b = rebindableButtons.get(selectedKey);
            b.setText(BIND_LABELS[next]);
            rebindBtn.setText("Кнопка: " + BIND_LABELS[next]);
            activity.rebindTouchButton(b, BIND_CODES[next]);
        });

        resetBtn.setOnClickListener(v -> {
            SharedPreferences.Editor ed = prefs.edit();
            for (String k : items.keySet()) {
                ed.remove("tle_tx_" + k).remove("tle_ty_" + k).remove("tle_sc_" + k).remove("tle_al_" + k).remove("tle_bind_" + k);
                View item = items.get(k);
                item.setTranslationX(0f); item.setTranslationY(0f);
                item.setScaleX(1f); item.setScaleY(1f); item.setAlpha(1f);
            }
            ed.apply();
            activity.recreateTouchOverlay();
        });

        doneBtn.setOnClickListener(v -> {
            isEditing = false;
            panel.setVisibility(View.GONE);
            activity.recreateTouchOverlay();
        });
    }
}
