/*
This file is part of FAgram Desktop,
the unofficial desktop client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/fagramdesktop/fadesktop/blob/dev/LEGAL
*/
#include "history/history_item_edition.h"

#include "api/api_text_entities.h"
#include "iv/iv_rich_page.h"
#include "main/main_session.h"

HistoryMessageEdition::HistoryMessageEdition(
	not_null<Main::Session*> session,
	const MTPDmessage &message)
: suggest(HistoryMessageSuggestInfo(message.vsuggested_post())) {
	isEditHide = message.is_edit_hide();
	isMediaUnread = message.is_media_unread();
	repeatPeriod = message.vschedule_repeat_period().value_or_empty();
	editDate = message.vedit_date().value_or(-1);
	textWithEntities = TextWithEntities{
		qs(message.vmessage()),
		Api::EntitiesFromMTP(
			session,
			message.ventities().value_or_empty())
	};
	replyMarkup = HistoryMessageMarkupData(message.vreply_markup());
	mtpMedia = message.vmedia();
	mtpReactions = message.vreactions();
	mtpFactcheck = message.vfactcheck();
	if (const auto data = message.vrich_message()) {
		richPage = Iv::ParseRichPage(
			session,
			*data,
			Iv::RichParseMode::Quotable);
	}
	views = message.vviews().value_or(-1);
	forwards = message.vforwards().value_or(-1);
	if (const auto mtpReplies = message.vreplies()) {
		replies = HistoryMessageRepliesData(mtpReplies);
	}
	invertMedia = message.is_invert_media();
	if (const auto rank = message.vfrom_rank()) {
		fromRank = qs(*rank);
	}

	const auto period = message.vttl_period();
	ttl = (period && period->v > 0) ? (message.vdate().v + period->v) : 0;
}
