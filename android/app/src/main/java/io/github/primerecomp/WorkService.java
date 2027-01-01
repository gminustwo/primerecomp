package io.github.primerecomp;

import android.app.Notification;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.app.PendingIntent;
import android.app.Service;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ServiceInfo;
import android.os.IBinder;
import android.os.PowerManager;

/**
 * While the game files are set up (runtime/ui/launcher.mm): Android then leaves the app and the build tools it started
 * alone when the player is in another app or the screen is off, and shows how far it is.
 */
public class WorkService extends Service {
    private static final String CHANNEL = "setup", TEXT = "text", PERCENT = "percent";
    private static final long MOST = 60 * 60 * 1000;  // ms that the processor is kept awake for
    private static boolean running, up;  // wanted; started (one is never stopped before: Android ends the app for that)
    private PowerManager.WakeLock awake;

    private static NotificationManager manager(Context context) {
        final NotificationManager m = context.getSystemService(NotificationManager.class);
        m.createNotificationChannel(new NotificationChannel(CHANNEL, context.getString(R.string.setup_channel),
                                                            NotificationManager.IMPORTANCE_LOW));
        return m;
    }

    private static Notification.Builder builder(Context context, String title, String text) {
        final Intent open = new Intent(context, PrimeActivity.class).setAction(Intent.ACTION_MAIN)
            .addCategory(Intent.CATEGORY_LAUNCHER).addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
        return new Notification.Builder(context, CHANNEL).setSmallIcon(android.R.drawable.stat_sys_download_done)
            .setContentTitle(title).setContentText(text)
            .setContentIntent(PendingIntent.getActivity(context, 0, open, PendingIntent.FLAG_IMMUTABLE));
    }

    private static Notification progress(Context context, String text, int percent) {
        return builder(context, context.getString(R.string.setup_title), text).setSmallIcon(android.R.drawable.stat_sys_download)
            .setProgress(100, Math.max(percent, 0), percent < 0).setOnlyAlertOnce(true).setOngoing(true).build();
    }

    /** How far it is (percent -1: unknown) */
    static synchronized void show(Context context, String text, int percent) {
        if (running) {
            manager(context).notify(1, progress(context, text, percent));
            return;
        }
        manager(context).cancel(2);
        try {
            context.startForegroundService(new Intent(context, WorkService.class).putExtra(TEXT, text).putExtra(PERCENT, percent));
            running = true;
        } catch (IllegalStateException e) {  // (started with the app in the background: the next call tries again)
            android.util.Log.i("Reprimed", "setup's notification: " + e);
        }
    }

    /** Done or failed; text null: nothing to say (the app is on the screen) */
    static synchronized void over(Context context, String text) {
        running = false;
        if (up) context.stopService(new Intent(context, WorkService.class));
        if (text != null) manager(context).notify(2, builder(context, context.getString(R.string.app_name), text).setAutoCancel(true).build());
    }

    @Override
    public int onStartCommand(Intent intent, int flags, int id) {
        manager(this);
        final String text = intent != null ? intent.getStringExtra(TEXT) : null;
        startForeground(1, progress(this, text != null ? text : "", intent != null ? intent.getIntExtra(PERCENT, -1) : -1),
                        ServiceInfo.FOREGROUND_SERVICE_TYPE_DATA_SYNC);
        if (awake == null) {
            awake = getSystemService(PowerManager.class).newWakeLock(PowerManager.PARTIAL_WAKE_LOCK, "reprimed:setup");
            awake.acquire(MOST);
        }
        synchronized (WorkService.class) {
            up = true;
            if (!running) stopSelf();  // over already
        }
        return START_NOT_STICKY;
    }

    @Override
    public void onDestroy() {
        synchronized (WorkService.class) {
            up = false;
        }
        if (awake != null && awake.isHeld()) awake.release();
        super.onDestroy();
    }

    /** (Android 15: it has been long enough) */
    @Override
    public void onTimeout(int id, int type) {
        stopSelf();
    }

    @Override
    public IBinder onBind(Intent intent) {
        return null;
    }
}
